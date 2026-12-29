#ifndef OPENSEARCH_TEXT_EXTRACT_H
#define OPENSEARCH_TEXT_EXTRACT_H

#include <stddef.h>

int opensearch_read_document(const char *path,
                             char **out_title,
                             char **out_body,
                             char *error,
                             size_t error_capacity);

#endif
