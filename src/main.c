#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Graph.h"
#include "Graphdegree.h"
#include "process.h"
#include "GraphClique.h"
#include "Graphminor.h"

extern int process_Graph(struct Graph* p, int k);
static int parse_graph6_into_Graph(const char* s, struct Graph* G)
{
    if (!s || !s[0]) return 0;
    unsigned char c0 = (unsigned char)s[0];
    if (c0 < 63 || c0 > 126) return 0;
    int n = (int)c0 - 63;
    if (n <= 0 || n > 62) return 0;

    G->n = 0;
    G->vertex = NULL;
    G->degree = NULL;
    G->colour = NULL;
    G->A = NULL;
    if (def_Graph(G, n) == -1)
    {
        return -1;
    }

    int needBits = n * (n - 1) / 2;
    int bitPos = 0;

    int idx = 1; 
    int cur = 0;
    int left = 0;

    for (int j = 1; j < n; ++j)
    {
        for (int i = 0; i < j; ++i)
        {
            if (bitPos >= needBits)
            {
                free_Graph(G);
                return 0;
            }

            if (left == 0)
            {
                unsigned char cc = (unsigned char)s[idx++];
                if (cc < 63 || cc > 126)
                {
                    free_Graph(G);
                    return 0;
                }
                cur = (int)cc - 63;
                left = 6;
            }

            int bit = (cur >> (left - 1)) & 1;
            left--;
            bitPos++;

            if (bit) add_edge(G, i, j);
        }
    }

    writeDegree(G);
    return 1;
}

int main(int argc, char* argv[])
{
    if (argc < 4)
    {
        printf("Usage: %s <K> <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int t = atoi(argv[1]);
    const char* filename = argv[2];
    const char* outname = argv[3];

    FILE* fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Cannot open input file: %s\n", filename);
        return 1;
    }

    graphFile = fopen(outname, "w");
    if (graphFile == NULL)
    {
        printf("Cannot open output file: %s\n", outname);
        fclose(fp);
        return 1;
    }

    char line[4096];
    long long cnt = 0;

    while (fgets(line, sizeof(line), fp))
    {
        size_t L = strlen(line);
        while (L > 0 && (line[L - 1] == '\n' || line[L - 1] == '\r'))
            line[--L] = '\0';
        if (L == 0)
            continue;
        struct Graph G;
        G.n = 0;
        G.vertex = NULL;
        G.degree = NULL;
        G.colour = NULL;
        G.A = NULL;
        int parse_ret = parse_graph6_into_Graph(line, &G);
        if (parse_ret == -1)
        {
            printf("Memory allocation failed while parsing graph6.\n");
            fclose(graphFile);
            fclose(fp);
            return -1;
        }
        if (parse_ret == 0)
        {
            printf("Bad line: %s\n", line);
            continue;
        }
        struct Graph* H = get_Complement(&G);
        if (H == NULL)
        {
            printf("Memory allocation failed while building complement graph.\n");
            free_Graph(&G);
            fclose(graphFile);
            fclose(fp);
            return -1;
        }
        int proc_ret = process_Graph(H, t);
        if (proc_ret == -1)
        {
            printf("Memory allocation failed while processing graph.\n");
            free_Graph(H);
            free(H);
            free_Graph(&G);
            fclose(graphFile);
            fclose(fp);
            return -1;
        }
        free_Graph(H);
        free(H);
        free_Graph(&G);
        cnt++;
        // if (cnt % 10000 == 0)
        //     printf("Processed %lld graphs...\n", cnt);
    }
    fclose(graphFile);
    fclose(fp);
    printf("Done Total processed graphs = %lld\n", cnt);
    printf("The number of candidate graph: %llu\n", get_kept_graphs_count());
    printf("The number of disregard graph: %llu\n", get_discarded_graphs_count());
    printf("Case 1: %llu\n", get_case1());
    printf("Case 2: %llu\n", get_case2());
    printf("Case 3: %llu\n", get_case3());
    printf("Case 4: %llu\n", get_case4());
    printf("Case 5: %llu\n", get_case5());
    printf("Case 6: %llu\n", get_case6());
    printf("Case 7: %llu\n", get_case7());

    return 0;
}