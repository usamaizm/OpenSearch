#include "opensearch/version.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    const char *version = opensearch_version();

    if (version == NULL || strcmp(version, "0.1.0") != 0) {
        (void)fprintf(stderr, "Unexpected version string.\n");
        return 1;
    }

    return 0;
}
