#include "opensearch/version.h"

#include <stdio.h>
#include <string.h>

static void print_usage(const char *program)
{
    (void)printf("Usage: %s [--help] [--version]\n", program);
}

int main(int argc, char **argv)
{
    if (argc == 1 || (argc == 2 && strcmp(argv[1], "--help") == 0)) {
        print_usage(argv[0]);
        return 0;
    }

    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        (void)printf("OpenSearch %s\n", opensearch_version());
        return 0;
    }

    (void)fprintf(stderr, "Unknown or invalid arguments. Use --help.\n");
    return 2;
}
