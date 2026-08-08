#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include "Graph.h"
#include "Graphdegree.h"
#include "Graphminor.h"

static int clique_dfs(struct Graph* G, int need, int* clique, int clique_sz, int* cand, int cand_sz)
{
    if (clique_sz == need)
    {
        return 1;
    }
    if (clique_sz + cand_sz < need)
    {
        return 0;
    }
    for (int i = 0; i < cand_sz; ++i) {
        int v = cand[i];
        if (G->degree && G->degree[v] < need - 1)
        {
            continue;
        }
        int new_cap = cand_sz - i - 1;
        int* newcand = (int*)malloc(new_cap * sizeof(int));
        if (newcand == NULL && new_cap > 0)
        {
            return -1;
        }
        int new_sz = 0;
        for (int j = i + 1; j < cand_sz; ++j) {
            int u = cand[j];
            if (has_edge(G, v, u)) {
                newcand[new_sz++] = u;
            }
        }
        clique[clique_sz] = v;
        int sub = clique_dfs(G, need, clique, clique_sz + 1, newcand, new_sz);
        if (sub == -1) {
            free(newcand);
            return -1;
        }
        if (sub == 1) {
            free(newcand);
            return 1;
        }
        free(newcand);
        if (clique_sz + (cand_sz - (i + 1)) < need)
        {
            return 0;
        }
    }
    return 0;
}

int contains_Kt_subgraph(struct Graph* G, int t)
{
    if (G==NULL)
    {
        return 0;
    }
    if (t <= 1) 
    {
        return 1;
    }
    if (t > G->n)
    {
        return 0;
    }
    writeDegree(G);
    int maxdeg = -1;
    for (int i = 0; i < G->n; ++i) {
        if (G->degree[i] > maxdeg)
        {
            maxdeg = G->degree[i];
        }
    }
    if (maxdeg < t - 1)
    {
        return 0;
    }
    int* cand = (int*)malloc(G->n * sizeof(int));
    int* clique = (int*)malloc(t * sizeof(int));
    if (cand == NULL || clique == NULL) {
        if (cand)
        {
            free(cand);
        }
        if (clique)
        {
            free(clique);
        }
        return -1;
    }
    for (int i = 0; i < G->n; ++i) cand[i] = i;
    int ok = clique_dfs(G, t, clique, 0, cand, G->n);
    free(cand);
    free(clique);
    return ok;
}

static int branch_adjacent(struct Graph* G, int* B1, int s1, int* B2, int s2)
{
    int i, j;
    for (i = 0; i < s1; ++i) {
        for (j = 0; j < s2; ++j) {
            if (has_edge(G, B1[i], B2[j]))
            {
                return 1;
            }
        }
    }
    return 0;
}

static int check_all_adjacent(struct Graph* G, int t, int** branch, int* size)
{
    int i, j;
    for (i = 0; i < t; ++i) {
        for (j = i + 1; j < t; ++j) {
            if (!branch_adjacent(G, branch[i], size[i], branch[j], size[j]))
            {
                return 0;
            }
        }
    }
    return 1;
}

static void dfs_choose(struct MinorCtx* ctx, int start, int depth)
{
    int n = ctx->n;
    int t = ctx->t;

    int i, u, v, k;
    int used;

    if (ctx->found)
    {
        return;
    }
    if (depth == t) {
        for (i = 0; i < t && !ctx->found; ++i) {
            v = ctx->choose[i];

            for (u = 0; u < n && !ctx->found; ++u) {
                if (u == v) 
                {
                    continue;
                }
                if (!has_edge(ctx->G, v, u)) 
                {
                    continue;
                }
                used = 0;
                for (k = 0; k < t; ++k) 
                {
                    if (ctx->choose[k] == u) 
                    { 
                        used = 1; break; 
                    }
                }
                if (used) 
                {
                    continue;
                }
                ctx->branch[i][1] = u;
                ctx->size[i] = 2;
                if (check_all_adjacent(ctx->G, t, ctx->branch, ctx->size)) 
                {
                    ctx->found = 1;
                    return;
                }
                ctx->size[i] = 1;
            }
        }
        return;
    }
    if (n - start < t - depth) 
    {
        return;
    }
    for (v = start; v < n; ++v) 
    {
        ctx->choose[depth] = v;
        dfs_choose(ctx, v + 1, depth + 1);
        if (ctx->found) 
        {
            return;
        }
    }
}

int has_Kt_minor_small_branch(struct Graph* G, int t)
{
    struct MinorCtx ctx;
    int i;
    if (G==NULL) 
    {
        return 0;
    }
    if (t <= 1)
    {
        return (G->n >= 1);
    }
    if (t > G->n) 
    {
        return 0;
    }
    writeDegree(G);
    ctx.G = G;
    ctx.n = G->n;
    ctx.t = t;
    ctx.found = 0;
    ctx.choose = (int*)malloc(ctx.n * sizeof(int));
    ctx.size = (int*)malloc(t * sizeof(int));
    ctx.branch = (int**)malloc(t * sizeof(int*));
    if (ctx.choose == NULL || ctx.size == NULL || ctx.branch == NULL) {
        if (ctx.choose)
        {
            free(ctx.choose);
        }
        if (ctx.size) 
        {
            free(ctx.size);
        }
        if (ctx.branch) 
        {
            free(ctx.branch);
        }
        return -1;
    }
    for (i = 0; i < t; ++i) {
        ctx.branch[i] = (int*)malloc(2 * sizeof(int));
        if (ctx.branch[i] == NULL) 
        {
            int k;
            for (k = 0; k < i; ++k) free(ctx.branch[k]);
            free(ctx.branch);
            free(ctx.size);
            free(ctx.choose);
            return -1;
        }
    }
    dfs_choose(&ctx, 0, 0);
    for (i = 0; i < t; ++i) free(ctx.branch[i]);
    free(ctx.branch);
    free(ctx.size);
    free(ctx.choose);
    return ctx.found;
}

static int cand_ok_with_previous3(struct MinorCtx3* ctx, int idx, int* cand, int csz)
{
    int j;
    for (j = 0; j < idx; ++j) {
        if (!branch_adjacent(ctx->G, ctx->branch[j], ctx->size[j], cand, csz))
        {
            return 0;
        }
    }
    return 1;
}

static void dfs_build_branch3(struct MinorCtx3* ctx, int idx)
{
    int n = ctx->n;
    int t = ctx->t;
    int root, u, w;
    if (ctx->found)
    {
        return;
    }
    if (idx == t)
    {
        ctx->found = 1;
        return;
    }
    root = ctx->roots[idx];
    if (ctx->used[root])
    {
        return;
    }
    ctx->used[root] = 1;
    for (u = 0; u < n && !ctx->found; ++u)
    {
        if (u == root)
        {
            continue;
        }
        if (ctx->used[u])
        {
            continue;
        }
        if (ctx->reserved[u])
        {
            continue;
        }
        if (!has_edge(ctx->G, root, u))
        {
            continue;
        }
        ctx->used[u] = 1;
        for (w = 0; w < n && !ctx->found; ++w)
        {
            if (w == root || w == u)
            {
                continue;
            }
            if (ctx->used[w])
            {
                continue;
            }
            if (ctx->reserved[w])
            {
                continue;
            }
            if (!(has_edge(ctx->G, root, w) || has_edge(ctx->G, u, w)))
            {
                continue;
            }
            ctx->used[w] = 1;
            ctx->branch[idx][0] = root;
            ctx->branch[idx][1] = u;
            ctx->branch[idx][2] = w;
            ctx->size[idx] = 3;
            if (cand_ok_with_previous3(ctx, idx, ctx->branch[idx], ctx->size[idx]))
            {
                dfs_build_branch3(ctx, idx + 1);
            }
            ctx->used[w] = 0;
        }
        ctx->used[u] = 0;
    }
    ctx->used[root] = 0;
}

static void dfs_choose_roots3(struct MinorCtx3* ctx, int start, int depth)
{
    int v;
    int n, t;
    n = ctx->n;
    t = ctx->t;

    if (ctx->found)
    {
        return;
    }
    if (depth == t) {
        for (v = 0; v < n; ++v) ctx->reserved[v] = 0;
        for (v = 0; v < t; ++v) ctx->reserved[ctx->roots[v]] = 1;
        for (v = 0; v < n; ++v) ctx->used[v] = 0;
        dfs_build_branch3(ctx, 0);
        return;
    }
    if (n - start < t - depth)
    {
        return;
    }
    for (v = start; v < n; ++v) {
        ctx->roots[depth] = v;
        dfs_choose_roots3(ctx, v + 1, depth + 1);
        if (ctx->found)
        {
            return;
        }
    }
}

int has_Kt_minor_small_branch_size3(struct Graph* G, int t)
{
    struct MinorCtx3 ctx;
    int i;
    if (G==NULL) 
    {
        return 0;
    }
    if (t <= 1)
    {
        return (G->n >= 1);
    }
    if (t > G->n)
    {
        return 0;
    }
    writeDegree(G);
    ctx.G = G;
    ctx.n = G->n;
    ctx.t = t;
    ctx.found = 0;
    ctx.roots = (int*)malloc(t * sizeof(int));
    ctx.reserved = (int*)malloc(ctx.n * sizeof(int));
    ctx.used = (int*)malloc(ctx.n * sizeof(int));
    ctx.size = (int*)malloc(t * sizeof(int));
    ctx.branch = (int**)malloc(t * sizeof(int*));
    if (ctx.roots == NULL || ctx.reserved == NULL || ctx.used == NULL || ctx.size == NULL || ctx.branch == NULL) {
        if (ctx.roots)
        {
            free(ctx.roots);
        }
        if (ctx.reserved) 
        {
            free(ctx.reserved);
        }
        if (ctx.used) 
        {
            free(ctx.used);
        }
        if (ctx.size) 
        {
            free(ctx.size);
        }
        if (ctx.branch) 
        {
            free(ctx.branch);
        }
        return -1;
    }
    for (i = 0; i < t; ++i) {
        ctx.branch[i] = (int*)malloc(3 * sizeof(int));
        if (ctx.branch[i] == NULL) {
            int k;
            for (k = 0; k < i; ++k)
            {
                free(ctx.branch[k]);
            }
            free(ctx.branch);
            free(ctx.size);
            free(ctx.used);
            free(ctx.reserved);
            free(ctx.roots);
            return -1;
        }
    }
    dfs_choose_roots3(&ctx, 0, 0);
    for (i = 0; i < t; ++i)
    {
        free(ctx.branch[i]);
    }
    free(ctx.branch);
    free(ctx.size);
    free(ctx.used);
    free(ctx.reserved);
    free(ctx.roots);
    return ctx.found;
}