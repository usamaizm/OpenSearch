#include "opensearch/search.h"
#include "opensearch/version.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program)
{
    (void)printf("Usage:\n  %s --help\n  %s --version\n  %s index <database> <file>\n  %s search <database> <query> [limit]\n",
                 program, program, program, program);
}

static int parse_limit(const char *text, size_t *out_limit)
{
    char *end = NULL;
    unsigned long value;
    if (text == NULL || out_limit == NULL || text[0] == '\0' || text[0] == '-') return 0;
    value = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || value == 0UL || value > 1000UL) return 0;
    *out_limit = (size_t)value;
    return 1;
}

static int run_index(const char *database, const char *path)
{
    opensearch_index *index = NULL;
    char error[512] = {0};
    if (!opensearch_index_open(database, &index, error, sizeof(error))) {
        (void)fprintf(stderr, "Cannot open index: %s\n", error); return 1;
    }
    if (!opensearch_index_file(index, path, error, sizeof(error))) {
        (void)fprintf(stderr, "Cannot index file: %s\n", error);
        opensearch_index_close(index); return 1;
    }
    (void)printf("Indexed: %s\n", path);
    opensearch_index_close(index);
    return 0;
}

static int run_search(const char *database, const char *query, size_t limit)
{
    opensearch_index *index = NULL;
    opensearch_search_result *results = NULL;
    size_t count = 0U;
    char error[512] = {0};
    if (!opensearch_index_open(database, &index, error, sizeof(error))) {
        (void)fprintf(stderr, "Cannot open index: %s\n", error); return 1;
    }
    if (!opensearch_search(index, query, limit, &results, &count, error, sizeof(error))) {
        (void)fprintf(stderr, "Search failed: %s\n", error);
        opensearch_index_close(index); return 1;
    }
    if (count == 0U) (void)printf("No results.\n");
    for (size_t i = 0U; i < count; ++i)
        (void)printf("%zu. %s\n   %s\n   %s\n", i + 1U, results[i].title, results[i].path, results[i].snippet);
    opensearch_search_results_free(results, count);
    opensearch_index_close(index);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 1 || (argc == 2 && strcmp(argv[1], "--help") == 0)) {
        print_usage(argv[0]); return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        (void)printf("OpenSearch %s\n", opensearch_version()); return 0;
    }
    if (argc == 4 && strcmp(argv[1], "index") == 0) return run_index(argv[2], argv[3]);
    if ((argc == 4 || argc == 5) && strcmp(argv[1], "search") == 0) {
        size_t limit = 10U;
        if (argc == 5 && !parse_limit(argv[4], &limit)) {
            (void)fprintf(stderr, "Invalid result limit (expected 1–1000).\n"); return 2;
        }
        return run_search(argv[2], argv[3], limit);
    }
    (void)fprintf(stderr, "Unknown or invalid arguments. Use --help.\n");
    return 2;
}
