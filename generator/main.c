#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "research.h"
#include "gencrit.h"
int nauty_geng_main(int argc, char *argv[]);

static void usage(void)
{
    printf("Hadwiger_Gencrit [--crit] [geng arguments]\n"
           "Generates J; always outputs its complement G.\n"
           "Always rejects K4 and independent %d-sets in J, and checks\n"
           "kappa(G_r) >= r-7 for r >= 8, INCLUDING the final graph.\n"
           "--crit enables edge-%d-critical filtering on G (default: OFF).\n"
           "--complement is accepted for compatibility; output is already G.\n"
           "--research has been removed. --geng-help shows native options.\n"
           "Shard: append i/m before the output filename, one process per shard.\n",
           INDEPENDENT_LIMIT, TARGET_CHI);
#if TARGET_CHI == 4 && INDEPENDENT_LIMIT == 4
    puts("Example: Hadwiger_Gencrit_n9 --crit -k -c -d3 -D5 9 20:22 G9.g6");
#else
    puts("Example: Hadwiger_Gencrit --crit -k -c -d2 -D6 14 36:40 G14.g6");
#endif
}

int main(int argc, char **argv)
{
    int count = 1, enable = 0, result;
    char **args = calloc((size_t)argc + 1, sizeof(*args));
    if (!args) { fputs("Out of memory\n", stderr); return 1; }
    args[0] = "geng";
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--help")) { usage(); free(args); return 0; }
        if (!strcmp(argv[i], "--crit")) { enable = 1; continue; }
        if (!strcmp(argv[i], "--complement")) continue;
        if (!strcmp(argv[i], "--geng-help")) { args[count++] = "--help"; continue; }
        if (!strncmp(argv[i], "--", 2)) {
            fprintf(stderr, "Unknown option: %s (use --help; --research was removed).\n", argv[i]);
            free(args); return 2;
        }
        args[count++] = argv[i];
    }
    if (count == 1) { usage(); free(args); return 0; }
    research_init(enable);
    result = nauty_geng_main(count, args);
    research_report();
    free(args);
    return result;
}
