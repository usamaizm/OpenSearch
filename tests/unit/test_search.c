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
    char document[128];
    char error[256] = {0};
    opensearch_index *index = NULL;
    opensearch_search_result *results = NULL;
    size_t count = 0U;
    int failed = 0;

    (void)snprintf(database, sizeof(database), "opensearch-test-%ld.db", (long)get_process_id());
    (void)snprintf(document, sizeof(document), "opensearch-test-%ld.html", (long)get_process_id());
    if (!write_file(document, "<html><title>Local discovery</title><body>SQLite makes local search fast.</body></html>")) return 1;
    if (!opensearch_index_open(database, &index, error, sizeof(error))) {
        (void)fprintf(stderr, "Index open failed: %s\n", error);
        failed = 1;
        goto done;
    }
    if (!opensearch_index_file(index, document, error, sizeof(error))) {
        (void)fprintf(stderr, "Indexing failed: %s\n", error);
        failed = 1;
        goto done;
    }
    if (!opensearch_search(index, "SQLite", 10U, &results, &count, error, sizeof(error))) {
        (void)fprintf(stderr, "Search failed: %s\n", error);
        failed = 1;
        goto done;
    }
    if (count != 1U || strcmp(results[0].title, "Local discovery") != 0 ||
        strstr(results[0].snippet, "SQLite") == NULL) {
        (void)fprintf(stderr, "Search returned unexpected results.\n");
        failed = 1;
    }

done:
    opensearch_search_results_free(results, count);
    opensearch_index_close(index);
    (void)remove(document);
    (void)remove(database);
    {
        char sidecar[140];
        (void)snprintf(sidecar, sizeof(sidecar), "%s-wal", database); (void)remove(sidecar);
        (void)snprintf(sidecar, sizeof(sidecar), "%s-shm", database); (void)remove(sidecar);
    }
    return failed;
}
