#pragma once
#include "nauty.h"
#ifndef TARGET_CHI
#define TARGET_CHI 7
#endif
#if TARGET_CHI < 4 || TARGET_CHI > MAXN
#error TARGET_CHI must be between 4 and MAXN
#endif
boolean prune_crit(graph *g, int n, int maxn);
boolean preprune_crit(graph *g, int n, int maxn);
void gencrit_reset(void);

/* Keep the production profile unchanged; use 4 for the independent n=9 test. */
#ifndef INDEPENDENT_LIMIT
#define INDEPENDENT_LIMIT 6
#endif
#if INDEPENDENT_LIMIT != 4 && INDEPENDENT_LIMIT != 6
#error INDEPENDENT_LIMIT must be 4 or 6
#endif
