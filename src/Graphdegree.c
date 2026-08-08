#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include "Graph.h"
#include "Graphdegree.h"
#include "Graphminor.h"

void writeDegree(struct Graph* p)
{
	int n = p->n;
	int i, j;
	for (i = 0; i < n; i++)
	{
		int num = 0;
		for (j = 0; j < n; j++)
		{
			num = num + read_Matrix(p->A, i, j);
		}
		p->degree[i] = num;
	}
}

int maxDegree(struct Graph* p)
{
	int n = p->n;
	int max = 0;
	int i;
	for (i = 0; i < n; i++)
	{
		if (p->degree[i] > max)
		{
			max = p->degree[i];
		}
	}
	return max;
}

int minDegree(struct Graph* p)
{
	int n = p->n;
	int min = n+1;
	int i;
	for (i = 0; i < n; i++)
	{
		if (p->degree[i] < min)
		{
			min = p->degree[i];
		}
	}
	return min;
}

int minDegreeVertex(struct Graph* p)
{
	int n = p->n;
	int min = 0;
	int i;
	for (i = 1; i < n; i++)
	{
		if (p->degree[i] < p->degree[min])
		{
			min = i;
		}
	}
	return min;
}

int Degreedecrease(struct Graph* p)
{
	int n = p->n;
	int i;
	for (i = 1; i < n; i++)
	{
		if (p->degree[i-1] < p->degree[i])
		{
			return 0;
		}
	}
	return 1;
}

int Degreecheck(struct Graph* p, int k)
{
	if (Degreedecrease(p) == 0)
	{
		return 0;
	}
	if (minDegree(p) < k)
	{
		return 0;
	}
	return 1;
}

int Degeneracy(struct Graph* p)
{
	int n = p->n;
	int* d = malloc(n * sizeof(int));
	int i;
	for (i = 0; i < n; i++)
	{
		d[i] = -1;
	}
	struct Graph *c = copy(p);
	int num = 0;
	while (c->n > 0)
	{
		d[num] = minDegree(c);
		num++;
		DeleteVertex(c, minDegreeVertex(c));
		c=RewriteGraph(c);
	}
	int max = -1;
	for (i = 0; i < n; i++)
	{
		if (d[i] > max)
		{
			max = d[i];
		}
	}
	return max;
}

int Degeneracycheck(struct Graph* p, int t)
{
	if (Degeneracy(p) < t - 1)
	{
		return 0;
	}
	return 1;
}