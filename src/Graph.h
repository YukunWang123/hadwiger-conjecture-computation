#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
struct Matrix
{
    int m;
    int n;
    int* data;
};

struct Graph
{
    int n;
    int* vertex;
    int* colour;
    int* degree;
    struct Matrix* A;
};

extern FILE* graphFile;

int def_Matrix(struct Matrix* p, int m, int n);
int write_Matrix(struct Matrix* p, int i, int j, int value);
int read_Matrix(struct Matrix* p, int i, int j);
int def_Graph(struct Graph* p, int n);
void reset_Graph(struct Graph* p);
void add_edge(struct Graph* p, int i, int j);
void free_Graph(struct Graph* g);
int input_Graph(struct Graph* p);
void output_Graph(struct Graph* p);
struct Graph* copy(struct Graph* p);
int countEdge(struct Graph* p);
void remove_edge(struct Graph* p, int i, int j);
int has_edge(struct Graph* p, int i, int j);
int DeleteVertex(struct Graph* p, int u);
struct Graph* RewriteGraph(struct Graph* p);
struct Graph* get_Complement(struct Graph* p);
void write_Graph_to_file(struct Graph* p);

#endif