#ifndef GRAPHMINOR_H
#define GRAPHMINOR_H

#include "Graph.h"

struct MinorCtx
{
    struct Graph* G;
    int n;
    int t;
    int found;

    int* choose;     
    int* size;       
    int** branch;    
};

struct MinorCtx3
{
    struct Graph* G;
    int n;
    int t;
    int found;

    int* roots;  
    int* reserved; 
    int* used;  
    int* size;  
    int** branch; 
};

int contains_Kt_subgraph(struct Graph* G, int t);
int has_Kt_minor_small_branch(struct Graph* G, int t);
static void dfs_build_branch3(struct MinorCtx3* ctx, int idx);
static int branch_adjacent(struct Graph* G, int* B1, int s1, int* B2, int s2);
static int check_all_adjacent(struct Graph* G, int t, int** branch, int* size); 
static void dfs_choose(struct MinorCtx* ctx, int start, int depth);
int has_Kt_minor_small_branch(struct Graph* G, int t);
static int cand_ok_with_previous3(struct MinorCtx3* ctx, int idx, int* cand, int csz);
static void dfs_build_branch3(struct MinorCtx3* ctx, int idx);
static void dfs_choose_roots3(struct MinorCtx3* ctx, int start, int depth);
int has_Kt_minor_small_branch_size3(struct Graph* G, int t);
#endif
