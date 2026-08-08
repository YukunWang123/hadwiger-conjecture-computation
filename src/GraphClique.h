#ifndef GRAPHCLIQUE_H
#define GRAPHCLIQUE_H

#include "Graph.h"

struct Set
{
    int* data;
    int n;    
    int index;  
};

int def_Set(struct Set* p, int n);
int add_Set(struct Set* p, int value);
void rearrange_Set(struct Set* p);
void Output_Set(struct Set* p);
void delete_Set1(struct Set* p, int value);
void delete_Set2(struct Set* p, int i);
int set_size(struct Set* s);
struct Set* copy_Set(const struct Set* src);
void free_Set(struct Set* p);
struct Set* get_Set_from_Matrix(struct Matrix* p, int k);
struct Set* intersect_Set(struct Set* A, struct Set* B);
int expand_clique(struct Graph* p, struct Set* S, struct Set* C, struct Set** best);
struct Set* max_clique_in_graph(struct Graph* p);
int Stabilitycheck(struct Graph* p, int k);
int NeighbourNoIndep3_ForDegree(struct Graph* G, int target_deg);

#endif