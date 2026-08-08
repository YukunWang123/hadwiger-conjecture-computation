#ifndef GRAPHCOLOUR_H
#define GRAPHCOLOUR_H

#include "Graph.h"

int CheckColour(struct Graph* p, int x);
void ColoredGraph(struct Graph* p, int first);
int countColour(struct Graph* p);
int Colourcheck(struct Graph* p, int k);
void freeColour(struct Graph* p);
int StrongColourCheck(struct Graph* p, int k);
int SuperStrongColourCheck(struct Graph* p, int k, int times);

#endif