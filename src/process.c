#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include "Graphdegree.h"
#include "Graphcolour.h"
#include "Graphdegree.h"
#include "Graphconnect.h"
#include "GraphClique.h"
#include "Graphminor.h"

static unsigned long long kept_graphs = 0;  
static unsigned long long discarded_graphs = 0; 
static unsigned long long case1 = 0;
static unsigned long long case2 = 0;
static unsigned long long case3 = 0;
static unsigned long long case4 = 0;
static unsigned long long case5 = 0;
static unsigned long long case6 = 0;
static unsigned long long case7 = 0;

int process_Graph(struct Graph* p, int k)
{
	int ret;
	writeDegree(p);
	freeColour(p);
	if (Colourcheck(p, k) == 0)
	{
		printf(".");
		discarded_graphs++;
		case1++;
		return 0;
	}
	freeColour(p);
	if (StrongColourCheck(p, k) == 0)
	{
		printf("@");
		discarded_graphs++;
		case2++;
		return 0;
	}
	freeColour(p);
	ret = NeighbourNoIndep3_ForDegree(p, k);
	if (ret == -1)
	{
		return -1;
	}
	if (ret == 0)
	{
		printf("%");
		discarded_graphs++;
		case3++;
		return 0;
	}
	freeColour(p);
	ret = SuperStrongColourCheck(p, k, 10000);
	if (ret == -1)
	{
		return -1;
	}
	if (ret == 0)
	{
		printf("^");
		discarded_graphs++;
		case4++;
		return 0;
	}
	/* 
	ret = Stabilitycheck(p, k);
	if (ret == -1)
	{
		return -1;
	}
	if (ret == 0)
	{
		...
		return 0;
	}
	*/
	ret = contains_Kt_subgraph(p, k);
	if (ret == -1)
	{
		return -1;
	}
	if (ret == 1)
	{
		printf("+");
		discarded_graphs++;
		case5++;
		return 0;
	}
	ret = has_Kt_minor_small_branch(p, k);
	if (ret == -1)
	{
		return -1;
	}
	if (ret == 1)
	{
		printf("-");
		discarded_graphs++;
		case6++;
		return 0;
	}
	ret = has_Kt_minor_small_branch_size3(p, k);
	if (ret == -1)
	{
		return -1;
	}
	if (ret == 1)
	{
		printf("=");
		discarded_graphs++;
		case7++;
		return 0;
	}
	printf("1");
	output_Graph(p);
	write_Graph_to_file(p);
	kept_graphs++;
	return 1;
}

unsigned long long get_kept_graphs_count(void)
{
	return kept_graphs;
}

unsigned long long get_discarded_graphs_count(void)
{
	return discarded_graphs;
}

unsigned long long get_case1(void)
{
	return case1;
}

unsigned long long get_case2(void)
{
	return case2;
}

unsigned long long get_case3(void)
{
	return case3;
}

unsigned long long get_case4(void)
{
	return case4;
}

unsigned long long get_case5(void)
{
	return case5;
}

unsigned long long get_case6(void)
{
	return case6;
}

unsigned long long get_case7(void)
{
	return case7;
}