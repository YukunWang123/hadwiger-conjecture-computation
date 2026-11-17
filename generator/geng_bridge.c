/* Two callbacks, one geng traversal. Never modify geng's graph in place. */
#define GENG_MAIN nauty_geng_main
#define PRUNE research_prune
#define PREPRUNE research_preprune
#define OUTPROC research_output
#include "geng.c"
#include "research.h"

void research_output(FILE *f, graph *g, int n)
{
    graph complement[MAXN];
    if (nooutput) return;
    /* geng special-cases order 1 without PRUNE. No graph below TARGET_CHI
       can pass critical filtering, including that special case. */
    if (crit_enabled && n < TARGET_CHI) return;
    make_complement(g, complement, n);
    if (nautyformat) writenauty(f, complement, n);
    else if (sparse6) writes6x(f, complement, n);
    else writeg6x(f, complement, n);
}
