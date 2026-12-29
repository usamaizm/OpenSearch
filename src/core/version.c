#include "opensearch/version.h"

#ifndef OPENSEARCH_VERSION
#define OPENSEARCH_VERSION "0.1.0"
#endif

const char *opensearch_version(void)
{
    return OPENSEARCH_VERSION;
}
