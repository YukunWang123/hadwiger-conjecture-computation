#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include "GraphClique.h"

int def_Set(struct Set* p, int n)
{
    p->n = n;
    p->data = (int*)malloc(n * sizeof(int));
    if (p->data == NULL)
    {
        p->index = -1;
        return -1;
    }
    p->index = -1;
    int i;
    for (i = 0; i < n; i++) 
    {
        p->data[i] = -1;
    }
    return 1;
}

int add_Set(struct Set* p, int value)
{
    if (p->index == p->n - 1) 
    {
        return 0;
    }
    p->index++;
    p->data[p->index] = value;
    return 1;
}

void rearrange_Set(struct Set* p)
{
    int n = p->n;
    int i,j;
    for (i = 0; i < n; i++)
    {
        if (p->data[i] == -1) 
        {
            continue;
        }
        for (j = i + 1; j < n; j++)
        {
            if (p->data[j] == p->data[i])
            {
                p->data[j] = -1;
            }
        }
    }
    for (i = 0; i < n; i++)
    {
        if (p->data[i] != -1)
        {
            continue;
        }
        for (j = n - 1; j > i; j--)
        {
            if (p->data[j] != -1)
            {
                int t = p->data[i];
                p->data[i] = p->data[j];
                p->data[j] = t;
                break;
            }
        }
    }
    i = 0;
    while (i < n && p->data[i] != -1)
    {
        i++;
    }
    p->index = i - 1;
}

void Output_Set(struct Set* p)
{
    rearrange_Set(p);
    int i;
    for (i = 0; i <= p->index; i++)
    {
        printf("%d ", p->data[i]);
    }
}

void delete_Set1(struct Set* p, int value)
{
    int i;
    for (i = 0; i < p->n; i++)
    {
        if (p->data[i] == value)
        {
            p->data[i] = -1;
        }
    }
    rearrange_Set(p);
}

void delete_Set2(struct Set* p, int i)
{
    if (i >= 0 && i < p->n)
    {
        p->data[i] = -1;
    }
}

int set_size(struct Set* p)
{
    return p->index + 1;
}

struct Set* copy_Set(const struct Set* src)
{
    struct Set* t = (struct Set*)malloc(sizeof(struct Set));
    if (t == NULL)
    {
        return NULL;
    }
    if (def_Set(t, src->n) == -1)
    {
        free(t);
        return NULL;
    }
    t->index = src->index;
    for (int i = 0; i < src->n; i++)
    {
        t->data[i] = src->data[i];
    }
    return t;
}

void free_Set(struct Set* p)
{
    if (!p) return;
    free(p->data);
    p->data = NULL;
    free(p);
}

struct Set* get_Set_from_Matrix(struct Matrix* p, int k)
{
    int n = p->n;
    struct Set* result = (struct Set*)malloc(sizeof(struct Set));
    if (result == NULL)
    {
        return NULL;
    }
    if (def_Set(result, n) == -1)
    {
        free(result);
        return NULL;
    }
    for (int i = 0; i < n; i++)
    {
        if (read_Matrix(p, k, i) == 1)
        {
            add_Set(result, i);
        }
    }
    return result;
}

struct Set* intersect_Set(struct Set* A, struct Set* B)
{
    rearrange_Set(A);
    rearrange_Set(B);

    int n1 = A->n;
    int n2 = B->n;
    int cap = n1 + n2 + 1;
    struct Set* result = (struct Set*)malloc(sizeof(struct Set));
    if (result == NULL)
    {
        return NULL;
    }
    if (def_Set(result, cap) == -1)
    {
        free(result);
        return NULL;
    }
    int i, j;
    for (i = 0; i < n1; i++)
    {
        int x = A->data[i];
        if (x == -1)
        {
            continue;
        }
        for (j = 0; j < n2; j++)
        {
            if (x == B->data[j])
            {
                add_Set(result, x);
                break;
            }
        }
    }
    rearrange_Set(result);
    int new_n;
    if (n1 < n2)
    {
        new_n = n1;
    }
    else
    {
        new_n = n2;
    }
    int* new_data = (int*)realloc(result->data, new_n * sizeof(int));
    if (new_data != NULL)
    {
        result->data = new_data;
        result->n = new_n;
        if (result->index > new_n - 1)
        {
            result->index = new_n - 1;
        }
    }
    else
    {
        result->n = cap;
    }
    return result;
}

int expand_clique(struct Graph* p, struct Set* S, struct Set* C, struct Set** best)
{
    struct Matrix* adj = p->A;
    rearrange_Set(S);
    rearrange_Set(C);
    int Ssz = set_size(S);
    int Csz = set_size(C);
    int bestsz = set_size(*best);
    if (Ssz + Csz <= bestsz)
    {
        return 1;
    }
    if (C->index < 0)
    {
        if (Ssz > bestsz)
        {
            struct Set* tmp = copy_Set(S);
            if (tmp == NULL)
            {
                return -1;
            }
            free_Set(*best);
            *best = tmp;
        }
        return 1;
    }
    for (int t = 0; t <= C->index; t++)
    {
        int u = C->data[t];
        if (u == -1)
        {
            continue;
        }
        struct Set* S2 = copy_Set(S);
        if (S2 == NULL)
        {
            return -1;
        }
        add_Set(S2, u);
        struct Set* Nu = get_Set_from_Matrix(adj, u);
        if (Nu == NULL)
        {
            free_Set(S2);
            return -1;
        }
        struct Set* C2 = intersect_Set(C, Nu);
        if (C2 == NULL)
        {
            free_Set(S2);
            free_Set(Nu);
            return -1;
        }
        if (expand_clique(p, S2, C2, best) == -1)
        {
            free_Set(S2);
            free_Set(Nu);
            free_Set(C2);
            return -1;
        }
        free_Set(S2);
        free_Set(Nu);
        free_Set(C2);
        delete_Set1(C, u);
        Ssz = set_size(S);
        Csz = set_size(C);
        bestsz = set_size(*best);
        if (Ssz + Csz <= bestsz)
        {
            return 1;
        }
    }
    return 1;
}

struct Set* max_clique_in_graph(struct Graph* p)
{
    struct Matrix* adj = p->A;
    int n = adj->n;
    struct Set* best = (struct Set*)malloc(sizeof(struct Set));
    if (best == NULL)
    {
        return NULL;
    }
    if (def_Set(best, n) == -1)
    {
        free(best);
        return NULL;
    }
    int v;
    for (v = 0; v < n; v++)
    {
        struct Set* S = (struct Set*)malloc(sizeof(struct Set));
        if (S == NULL)
        {
            free_Set(best);
            return NULL;
        }
        if (def_Set(S, n) == -1)
        {
            free(S);
            free_Set(best);
            return NULL;
        }
        add_Set(S, v);
        struct Set* C = get_Set_from_Matrix(adj, v);
        if (C == NULL)
        {
            free_Set(S);
            free_Set(best);
            return NULL;
        }
        if (expand_clique(p, S, C, &best) == -1)
        {
            free_Set(S);
            free_Set(C);
            free_Set(best);
            return NULL;
        }
        free_Set(S);
        free_Set(C);
    }
    rearrange_Set(best);
    return best;
}

int Stabilitycheck(struct Graph* p, int k)
{
    int n = p->n;
    struct Graph* comp = get_Complement(p);
    if (comp == NULL)
    {
        return -1;
    }
    struct Set* clique = max_clique_in_graph(comp);
    if (clique == NULL)
    {
        free_Graph(comp);   
        free(comp);
        return -1;
    }
    int x = set_size(clique);
    free_Set(clique);
    free_Graph(comp);   
    free(comp);
    if (x == 0)
    {
        return -1;
    }
    if ((0.51338 * n / x) >= 7)
    {
        return 0;
    }
    if (x >= 3 && (n / (2 * x - 2)) >= 7)
    {
        return 0;
    }
    return 1;
}

int NeighbourNoIndep3_ForDegree(struct Graph* G, int target_deg)
{
    if (G==NULL || G->A==NULL)
    {
        return 0;
    }
    int n = G->n;
    for (int v = 0; v < n; v++)
    {
        if (G->degree[v] != target_deg)
        {
            continue;
        }
        int* N = (int*)malloc(n * sizeof(int));
        if (N == NULL)
        {
            return -1;
        }
        int cnt = 0;
        for (int u = 0; u < n; u++)
        {
            if (u != v && has_edge(G, v, u) == 1)
            {
                N[cnt] = u;
                cnt = cnt + 1;
            }
        }
        for (int i = 0; i < cnt; i++)
        {
            int a = N[i];
            for (int j = i + 1; j < cnt; j++)
            {
                int b = N[j];
                if (has_edge(G, a, b) == 1)
                {
                    continue;
                }
                for (int k = j + 1; k < cnt; k++)
                {
                    int c = N[k];
                    if (has_edge(G, a, c) == 1)
                    {
                        continue;
                    }
                    if (has_edge(G, b, c) == 1)
                    {
                        continue;
                    }
                    free(N);
                    return 0;
                }
            }
        }
        free(N);
    }
    return 1;
}