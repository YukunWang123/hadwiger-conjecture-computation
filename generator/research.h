#pragma once
#include "nauty.h"
int ConnectedCheck(graph *g, int n);
int GetConnectivity(graph *g, int n);
/* 0 = pass, 1 = below threshold, -1 = error; never modifies g. */
int ConnectivityCheck(graph *g, int n, int threshold);
int Reject_Independent4(graph *g, int n, int maxn);
/* Incremental: parent must already have passed this same predicate. */
int Reject_Independent6(graph *g, int n, int maxn);
int Reject_K4(graph *g, int n, int maxn);
int Reject_K6(graph *g, int n, int maxn);
void make_complement(const graph *g, graph *complement, int n);
int research_prune(graph *g, int n, int maxn);
int research_preprune(graph *g, int n, int maxn);
void research_init(int enable);
void research_report(void);
extern int crit_enabled;
