#include "opensearch/search.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <process.h>
#define get_process_id _getpid
#else
#include <unistd.h>
#define get_process_id getpid
#endif

static int write_file(const char *path, const char *contents)
{
    FILE *file = fopen(path, "wb");
    if (file == NULL) return 0;
    if (fwrite(contents, 1U, strlen(contents), file) != strlen(contents)) {
        (void)fclose(file);
        return 0;
    }
    return fclose(file) == 0;
}

int main(void)
{
    char database[128];
    char html[128];
    char text[128];
    char error[256] = {0};
    opensearch_index *index = NULL;
    opensearch_search_result *results = NULL;
    size_t count = 0U;
    int failed = 0;

    (void)snprintf(database, sizeof(database), "opensearch-test-%ld.db", (long)get_process_id());
    (void)snprintf(html, sizeof(html), "opensearch-test-%ld.html", (long)get_process_id());
    (void)snprintf(text, sizeof(text), "opensearch-test-%ld.txt", (long)get_process_id());
    if (!write_file(html, "<html><title>Local discovery</title><body><p>SQLite makes local search fast.</p><script>hiddenTerm</script></body></html>") ||
        !write_file(text, "Federation and resilient community indexes.")) return 1;

    if (!opensearch_index_open(database, &index, error, sizeof(error))) {
        (void)fprintf(stderr, "Index open failed: %s\n", error); failed = 1; goto done;
    }
    if (!opensearch_index_file(index, html, error, sizeof(error)) ||
        !opensearch_index_file(index, text, error, sizeof(error))) {
        (void)fprintf(stderr, "Indexing failed: %s\n", error); failed = 1; goto done;
    }
    if (!opensearch_search(index, "SQLite", 10U, &results, &count, error, sizeof(error))) {
        (void)fprintf(stderr, "HTML search failed: %s\n", error); failed = 1; goto done;
    }
    if (count != 1U || strcmp(results[0].title, "Local discovery") != 0 ||
        strstr(results[0].snippet, "SQLite") == NULL || strstr(results[0].snippet, "hiddenTerm") != NULL) {
        (void)fprintf(stderr, "HTML assertion failed: count=%zu title='%s' snippet='%s'\n", count, count > 0U ? results[0].title : "", count > 0U ? results[0].snippet : ""); failed = 1;
    }
    opensearch_search_results_free(results, count); results = NULL; count = 0U;
    if (!opensearch_search(index, "federation", 10U, &results, &count, error, sizeof(error)) ||
        count != 1U || strcmp(results[0].title, strrchr(text, '/') == NULL ? text : strrchr(text, '/') + 1) != 0) {
        (void)fprintf(stderr, "Plain-text search returned unexpected results: %s\n", error); failed = 1;
    }
    opensearch_search_results_free(results, count); results = NULL; count = 0U;
    if (!write_file(text, "Replaced content contains no old topic." ) ||
        !opensearch_index_file(index, text, error, sizeof(error)) ||
        !opensearch_search(index, "federation", 10U, &results, &count, error, sizeof(error)) || count != 0U) {
        (void)fprintf(stderr, "Re-indexing did not replace the previous document.\n"); failed = 1;
    }

done:
    opensearch_search_results_free(results, count);
    opensearch_index_close(index);
    (void)remove(html);
    (void)remove(text);
    (void)remove(database);
    {
        char sidecar[140];
        (void)snprintf(sidecar, sizeof(sidecar), "%s-wal", database); (void)remove(sidecar);
        (void)snprintf(sidecar, sizeof(sidecar), "%s-shm", database); (void)remove(sidecar);
    }
    return failed;
}
