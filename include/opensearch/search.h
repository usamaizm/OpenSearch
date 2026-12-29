#ifndef OPENSEARCH_SEARCH_H
#define OPENSEARCH_SEARCH_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct opensearch_index opensearch_index;

typedef struct {
    char *path;
    char *title;
    char *snippet;
    double score;
} opensearch_search_result;

int opensearch_index_open(const char *database_path,
                          opensearch_index **out_index,
                          char *error,
                          size_t error_capacity);
void opensearch_index_close(opensearch_index *index);

int opensearch_index_file(opensearch_index *index,
                          const char *file_path,
                          char *error,
                          size_t error_capacity);

int opensearch_search(opensearch_index *index,
                      const char *query,
                      size_t limit,
                      opensearch_search_result **out_results,
                      size_t *out_count,
                      char *error,
                      size_t error_capacity);
void opensearch_search_results_free(opensearch_search_result *results,
                                    size_t count);

#ifdef __cplusplus
}
#endif

#endif
