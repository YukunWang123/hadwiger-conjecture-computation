#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include <time.h>

int CheckColour(struct Graph* p, int x)
{
    int i;
    int n = p->n;
    for (i = 0; i < n; i++)
    {
        if ((read_Matrix(p->A, x, i) == 1) && (p->colour[x] == p->colour[i]))
        {
            return 0;
        }
    }
    return 1;
}

void ColoredGraph(struct Graph* p, int first)
{
    int i, j;
    int n = p->n;
    p->colour[first] = 1;
    for (i = 0; i < n; i++)
    {
        if (i != first)
        {
            for (j = 1; 1; j++)
            {
                p->colour[i] = j;
                if (CheckColour(p, i) == 1)
                {
                    break;
                }
            }
        }
    }
}

int countColour(struct Graph* p)
{
    int n = p->n;
    int i;
    int max = p->colour[0];
    for (i = 1; i < n; i++)
    {
        if (p->colour[i] > max)
        {
            max = p->colour[i];
        }
    }
    return max;
}

int Colourcheck(struct Graph* p, int k)
{
    ColoredGraph(p, 0);
    if (countColour(p) < k)
    {
        return 0;
    }
    return 1;
}

void freeColour(struct Graph* p)
{
    int n = p->n;
    int i;
    for (i = 0; i < n; i++)
    {
        p->colour[i] = 0;
    }
}

int StrongColourCheck(struct Graph* p, int k)
{
    int n = p->n;
    int i;
    for (i = 0; i < n; i++)
    {
        ColoredGraph(p, i);
        if (countColour(p) < k)
        {
            return 0;
        }
        freeColour(p);
    }
    return 1;
}

static int is_colour_ok_partial(struct Graph* p, int v, int c)
{
    int u, n = p->n;
    for (u = 0; u < n; u++)
    {
        if (u == v) 
        { 
            continue; 
        }
        if (p->colour[u] == 0) 
        { 
            continue; 
        }
        if (has_edge(p, v, u) == 1 && p->colour[u] == c)
        {
            return 0;
        }
    }
    return 1;
}

static void assign_random_legal_colour(struct Graph* p, int v)
{
    int n = p->n;
    for (int t = 0; t < 20; t++)
    {
        int c = (rand() % n) + 1;
        if (is_colour_ok_partial(p, v, c))
        {
            p->colour[v] = c;
            return;
        }
    }
    for (int c = 1; c <= n; c++)
    {
        if (is_colour_ok_partial(p, v, c))
        {
            p->colour[v] = c;
            return;
        }
    }
}

int SuperStrongColourCheck(struct Graph* p, int k, int times)
{
    int n = p->n;
    if (n <= 0)
    {
        return 1;
    }
    if (times <= 0)
    {
        return 1;
    }
    static int seeded = 0;
    if (seeded == 0)
    {
        srand((unsigned)time(NULL));
        seeded = 1;
    }
    int* chosen = (int*)malloc(n * sizeof(int));
    if (chosen == NULL)
    {
        return -1;
    }
    for (int t = 0; t < times; t++)
    {
        for (int i = 0; i < n; i++) 
        {
            p->colour[i] = 0;
            chosen[i] = 0;
        }
        int first = rand() % n;
        chosen[first] = 1;
        p->colour[first] = 1;
        for (int step = 1; step < n; step++)
        {
            int remaining = n - step;
            int pick = rand() % remaining;

            int v = -1;
            for (int i = 0; i < n; i++) {
                if (chosen[i]) continue;
                if (pick == 0) { v = i; break; }
                pick--;
            }
            if (v == -1)
            {
                free(chosen);
                return 1;
            }
            chosen[v] = 1;
            int j;
            for (j = 1; j <= n; j++)
            {
                p->colour[v] = j;
                if (CheckColour(p, v) == 1) break;
            }
            if (j > n) {
                free(chosen);
                return 1;
            }
        }
        if (countColour(p) <= k - 1)
        {
            free(chosen);
            return 0;
        }
    }
    free(chosen);
    return 1;
}