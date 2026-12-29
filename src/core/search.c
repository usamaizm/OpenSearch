#include "opensearch/search.h"
#include "text_extract.h"

#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct opensearch_index { sqlite3 *database; };

static void set_error(char *error, size_t capacity, const char *message)
{
    if (error != NULL && capacity > 0U) (void)snprintf(error, capacity, "%s", message);
}

static char *duplicate_string(const unsigned char *value)
{
    const char *source = value == NULL ? "" : (const char *)value;
    size_t length = strlen(source);
    char *copy = (char *)malloc(length + 1U);
    if (copy != NULL) (void)memcpy(copy, source, length + 1U);
    return copy;
}

int opensearch_index_open(const char *database_path, opensearch_index **out_index,
                          char *error, size_t error_capacity)
{
    static const char schema[] =
        "CREATE VIRTUAL TABLE IF NOT EXISTS documents USING fts5("
        "path UNINDEXED, title, body, tokenize='unicode61');";
    opensearch_index *index;
    char *sqlite_error = NULL;
    int result;

    if (out_index == NULL || database_path == NULL) return 0;
    *out_index = NULL;
    if (error != NULL && error_capacity > 0U) error[0] = '\0';
    index = (opensearch_index *)calloc(1U, sizeof(*index));
    if (index == NULL) { set_error(error, error_capacity, "Out of memory."); return 0; }
    result = sqlite3_open_v2(database_path, &index->database,
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, NULL);
    if (result != SQLITE_OK) {
        set_error(error, error_capacity, index->database == NULL ? "Cannot open database." : sqlite3_errmsg(index->database));
        if (index->database != NULL) (void)sqlite3_close(index->database);
        free(index);
        return 0;
    }
    (void)sqlite3_busy_timeout(index->database, 5000);
    result = sqlite3_exec(index->database, schema, NULL, NULL, &sqlite_error);
    if (result != SQLITE_OK) {
        set_error(error, error_capacity, sqlite_error == NULL ? "FTS5 initialization failed." : sqlite_error);
        sqlite3_free(sqlite_error);
        (void)sqlite3_close(index->database);
        free(index);
        return 0;
    }
    *out_index = index;
    return 1;
}

void opensearch_index_close(opensearch_index *index)
{
    if (index != NULL) { (void)sqlite3_close(index->database); free(index); }
}

int opensearch_index_file(opensearch_index *index, const char *file_path,
                          char *error, size_t error_capacity)
{
    sqlite3_stmt *remove_statement = NULL;
    sqlite3_stmt *insert_statement = NULL;
    char *title = NULL;
    char *body = NULL;
    int result = 0;

    if (error != NULL && error_capacity > 0U) error[0] = '\0';
    if (index == NULL || file_path == NULL) return 0;
    if (!opensearch_read_document(file_path, &title, &body, error, error_capacity)) return 0;
    if (sqlite3_exec(index->database, "BEGIN IMMEDIATE;", NULL, NULL, NULL) != SQLITE_OK) goto cleanup;
    if (sqlite3_prepare_v2(index->database, "DELETE FROM documents WHERE path = ?1;", -1, &remove_statement, NULL) != SQLITE_OK) goto rollback;
    if (sqlite3_bind_text(remove_statement, 1, file_path, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_step(remove_statement) != SQLITE_DONE) goto rollback;
    (void)sqlite3_finalize(remove_statement);
    remove_statement = NULL;
    if (sqlite3_prepare_v2(index->database,
        "INSERT INTO documents(path, title, body) VALUES(?1, ?2, ?3);",
        -1, &insert_statement, NULL) != SQLITE_OK) goto rollback;
    if (sqlite3_bind_text(insert_statement, 1, file_path, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(insert_statement, 2, title, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(insert_statement, 3, body, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_step(insert_statement) != SQLITE_DONE) goto rollback;
    (void)sqlite3_finalize(insert_statement);
    insert_statement = NULL;
    if (sqlite3_exec(index->database, "COMMIT;", NULL, NULL, NULL) != SQLITE_OK) goto cleanup;
    result = 1;
    goto cleanup;
rollback:
    set_error(error, error_capacity, sqlite3_errmsg(index->database));
    (void)sqlite3_exec(index->database, "ROLLBACK;", NULL, NULL, NULL);
cleanup:
    (void)sqlite3_finalize(remove_statement);
    (void)sqlite3_finalize(insert_statement);
    if (!result && error != NULL && error_capacity > 0U && error[0] == '\0')
        set_error(error, error_capacity, sqlite3_errmsg(index->database));
    free(title);
    free(body);
    return result;
}

int opensearch_search(opensearch_index *index, const char *query, size_t limit,
                      opensearch_search_result **out_results, size_t *out_count,
                      char *error, size_t error_capacity)
{
    sqlite3_stmt *statement = NULL;
    opensearch_search_result *results = NULL;
    size_t count = 0U;
    int status;

    if (out_results == NULL || out_count == NULL) return 0;
    *out_results = NULL;
    *out_count = 0U;
    if (error != NULL && error_capacity > 0U) error[0] = '\0';
    if (index == NULL || query == NULL || limit == 0U || limit > 1000U) {
        set_error(error, error_capacity, "Invalid search arguments (limit must be 1–1000).");
        return 0;
    }
    status = sqlite3_prepare_v2(index->database,
        "SELECT path, title, snippet(documents, 2, '[', ']', ' … ', 12), bm25(documents) "
        "FROM documents WHERE documents MATCH ?1 ORDER BY bm25(documents) LIMIT ?2;",
        -1, &statement, NULL);
    if (status != SQLITE_OK) goto fail;
    if (sqlite3_bind_text(statement, 1, query, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_int64(statement, 2, (sqlite3_int64)limit) != SQLITE_OK) goto fail;
    results = (opensearch_search_result *)calloc(limit, sizeof(*results));
    if (results == NULL) { set_error(error, error_capacity, "Out of memory."); goto fail; }
    while ((status = sqlite3_step(statement)) == SQLITE_ROW) {
        opensearch_search_result *item = &results[count];
        item->path = duplicate_string(sqlite3_column_text(statement, 0));
        item->title = duplicate_string(sqlite3_column_text(statement, 1));
        item->snippet = duplicate_string(sqlite3_column_text(statement, 2));
        item->score = sqlite3_column_double(statement, 3);
        if (item->path == NULL || item->title == NULL || item->snippet == NULL) {
            ++count;
            set_error(error, error_capacity, "Out of memory.");
            goto fail;
        }
        ++count;
    }
    if (status != SQLITE_DONE) goto fail;
    (void)sqlite3_finalize(statement);
    *out_results = results;
    *out_count = count;
    return 1;
fail:
    if (error != NULL && error_capacity > 0U && error[0] == '\0')
        set_error(error, error_capacity, sqlite3_errmsg(index->database));
    (void)sqlite3_finalize(statement);
    opensearch_search_results_free(results, count);
    return 0;
}

void opensearch_search_results_free(opensearch_search_result *results, size_t count)
{
    if (results == NULL) return;
    for (size_t i = 0U; i < count; ++i) {
        free(results[i].path);
        free(results[i].title);
        free(results[i].snippet);
    }
    free(results);
}
