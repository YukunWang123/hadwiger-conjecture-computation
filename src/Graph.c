#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include "Graphdegree.h"
#include "Graphcolour.h"
#include "Graphdegree.h"
#include "Graphconnect.h"

FILE* graphFile = NULL;

int def_Matrix(struct Matrix* p, int m, int n)
{
	p->m = m;
	p->n = n;

	p->data = malloc(m * n * sizeof(int));
	if (p->data == NULL)
	{
		return -1;
	}

	int i, j;
	for (i = 0; i < p->m; i++)
	{
		for (j = 0; j < p->n; j++)
		{
			write_Matrix(p, i, j, 0);
		}
	}
	return 1;
}

int write_Matrix(struct Matrix* p, int i, int j, int value)
{
	if (i < p->m && j < p->n)
	{
		p->data[i * (p->n) + j] = value;
		return 1;
	}
	return 0;
}

int read_Matrix(struct Matrix* p, int i, int j)
{
	if (i < p->m && j < p->n)
	{
		return p->data[i * (p->n) + j];
	}
	return -1;
}

int def_Graph(struct Graph* p, int n)
{
	p->n = n;
	p->vertex = NULL;
	p->degree = NULL;
	p->colour = NULL;
	p->A = NULL;

	p->vertex = malloc(n * sizeof(int));
	if (p->vertex == NULL)
	{
		return -1;
	}
	p->degree = malloc(n * sizeof(int));
	if (p->degree == NULL)
	{
		free(p->vertex);
		p->vertex = NULL;
		return -1;
	}
	p->colour = malloc(n * sizeof(int));
	if (p->colour == NULL)
	{

		free(p->vertex);
		free(p->degree);
		p->vertex = NULL;
		p->degree = NULL;
		return -1;
	}
	p->A = malloc(sizeof(struct Matrix));
	if (p->A == NULL)
	{
		free(p->vertex);
		free(p->degree);
		free(p->colour);
		p->vertex = NULL;
		p->degree = NULL;
		p->colour = NULL;
		return -1;
	}
	if (def_Matrix(p->A, n, n) == -1)
	{
		free(p->A);
		free(p->vertex);
		free(p->degree);
		free(p->colour);
		p->A = NULL;
		p->vertex = NULL;
		p->degree = NULL;
		p->colour = NULL;
		return -1;
	}
	int i = 0;
	for (i = 0; i < n; i++)
	{
		p->vertex[i] = i;
		p->degree[i] = 0;
		p->colour[i] = 0;
	}
	return 1;
}

void reset_Graph(struct Graph* p)
{
	int n = p->n;
	int i, j;
	for (i = 0; i < n; i++)
	{
		p->vertex[i] = 0;
		p->colour[i] = 0;
		p->degree[i] = 0;
	}
	for (i = 0; i < n; i++)
	{
		for (j = 0; j < n; j++)
		{
			write_Matrix(p->A, i, j, 0);
		}
	}
}

void add_edge(struct Graph* p, int i, int j)
{
	if (i == j)
	{
		return;
	}
	write_Matrix(p->A, i, j, 1);
	write_Matrix(p->A, j, i, 1);
}

void free_Graph(struct Graph* g)
{
	if (g == NULL) 
	{ 
		return; 
	}
	if (g->A)
	{
		if (g->A->data) free(g->A->data);
		free(g->A);
		g->A = NULL;
	}
	if (g->vertex)
	{
		free(g->vertex);
		g->vertex = NULL;
	}
	if (g->degree)
	{
		free(g->degree);
		g->degree = NULL;
	}
	if (g->colour)
	{
		free(g->colour);
		g->colour = NULL;
	}
}
int input_Graph(struct Graph* p)
{
	int n, num, i;
	printf("Please input the number of Vertices\n");
	scanf("%d", &n);
	printf("Please input the number of edges\n");
	scanf("%d", &num);
	if (def_Graph(p, n) == -1)
	{
		return -1;
	}
	for (i = 0; i < num; i++)
	{
		printf("Please input the two vertices connecting with %dth edge\n", i + 1);
		int u, v;
		scanf("%d", &u);
		scanf("%d", &v);
		add_edge(p, u, v);
	}
	writeDegree(p);
	return 1;
}

void output_Graph(struct Graph* p)
{
	int n = p->n;
	int i, j;
	printf("Vertices:");
	for (i = 0; i < n; i++)
	{
		printf("%9d", p->vertex[i]);
	}
	printf("\n");
	printf("colour:  ");
	for (i = 0; i < n; i++)
	{
		printf("%9d", p->colour[i]);
	}
	printf("\n");
	printf("degree:  ");
	for (i = 0; i < n; i++)
	{
		printf("%9d", p->degree[i]);
	}
	printf("\n");
	printf("\n");
	printf("Matrix:\n");
	for (i = 0; i < n; i++)
	{
		for (j = 0; j < n; j++)
		{
			printf("%9d", read_Matrix(p->A, i, j));
		}
		printf("\n");
	}
}

struct Graph* copy(struct Graph* p)
{
	int n = p->n;
	struct Graph* result = malloc(sizeof(struct Graph));
	if (result == NULL)
	{
		return NULL;
	}
	if (def_Graph(result, n) == -1)
	{
		free(result);
		return NULL;
	}
	int i, j;
	for (i = 0; i < n; i++)
	{
		result->vertex[i] = p->vertex[i];
		result->degree[i] = p->degree[i];
		result->colour[i] = p->colour[i];
	}
	for (i = 0; i < n; i++)
	{
		for (j = 0; j < n; j++)
		{
			write_Matrix(result->A, i, j, read_Matrix(p->A, i, j));
		}
	}
	return result;
}

int countEdge(struct Graph* p)
{
	int i, j;
	int num = 0;
	for (i = 0; i < p->n; i++)
	{
		for (j = 0; j <= i; j++)
		{
			num = num + read_Matrix(p->A, i, j);
		}
	}
	return num;
}

void remove_edge(struct Graph* p, int i, int j)
{
	write_Matrix(p->A, i, j, 0);
	write_Matrix(p->A, j, i, 0);
}

int has_edge(struct Graph* p, int i, int j)
{
	return read_Matrix(p->A, i, j);
}

int DeleteVertex(struct Graph* p, int u)
{
	int n = p->n;
	if (u > n - 1)
	{
		return 0;
	}
	p->vertex[u] = -1;
	return 1;
}

struct Graph* RewriteGraph(struct Graph* p)
{
	int n = p->n;
	int num = 0;
	int i, j;
	for (i = 0; i < p->n; i++)
	{
		if (p->vertex[i] == -1)
		{
			num++;
		}
	}
	int new_n = n - num;
	int* newvertex = (int*)malloc(new_n * sizeof(int));
	if (newvertex == NULL)
	{
		return NULL;
	}
	int index = 0;
	for (i = 0; i < n; i++)
	{
		if (p->vertex[i] != -1)
		{
			newvertex[index] = p->vertex[i];
			index++;
		}
	}
	struct Matrix* copy = (struct Matrix*)malloc(sizeof(struct Matrix));
	if (copy == NULL)
	{
		free(newvertex);
		return NULL;
	}
	if (def_Matrix(copy, new_n, new_n) == -1)
	{
		free(copy);
		free(newvertex);
		return NULL;
	}
	int newi = 0;
	int newj = 0;
	for (i = 0; i < n; i++)
	{
		if (p->vertex[i] != -1)
		{
			for (j = 0; j < n; j++)
			{
				if (p->vertex[j] != -1)
				{
					write_Matrix(copy, newi, newj, read_Matrix(p->A, i, j));
					newj++;
				}
			}
			newi++;
			newj = 0;
		}
	}
	struct Graph tmp;
	if (def_Graph(&tmp, new_n) == -1)
	{
		free(copy->data);
		free(copy);
		free(newvertex);
		return NULL;
	}
	for (i = 0; i < new_n; i++)
	{
		tmp.vertex[i] = newvertex[i];
	}
	for (i = 0; i < new_n; i++)
	{
		for (j = 0; j < new_n; j++)
		{
			write_Matrix(tmp.A, i, j, read_Matrix(copy, i, j));
		}
	}
	writeDegree(&tmp);
	free_Graph(p);
	*p = tmp;
	free(copy->data);
	free(copy);
	free(newvertex);
	return p;
}

struct Graph* get_Complement(struct Graph* p)
{
	int n = p->n;
	struct Graph* result = malloc(sizeof(struct Graph));
	if (result == NULL)
	{
		return NULL;
	}
	if (def_Graph(result, n) == -1)
	{
		free(result);
		return NULL;
	}
	struct Matrix M;
	M.data = NULL;
	if (def_Matrix(&M, n, n) == -1)
	{
		free_Graph(result);
		free(result);
		return NULL;
	}
	int i, j;
	for (i = 0; i < n; i++)
	{
		for (j = 0; j < n; j++)
		{
			if (i != j)
			{
				write_Matrix(&M, i, j, 1);
			}
		}
	}
	for (i = 0; i < n; i++)
	{
		for (j = 0; j < n; j++)
		{
			write_Matrix(result->A, i, j, read_Matrix(&M, i, j) - read_Matrix(p->A, i, j));
		}
	}
	free(M.data);
	writeDegree(result);
	return result;
}

static int encode_graph6_from_Graph(const struct Graph* G, char* out, int outsz)
{
	int n = G->n;
	if (n <= 0 || n > 62) 
	{
		return 0;
	}
	int needBits = n * (n - 1) / 2;
	int needChars = 1 + (needBits + 5) / 6;
	if (outsz < needChars + 1) 
	{
		return 0;
	}
	int pos = 0;
	char c = (char)(n + 63);
	out[pos] = c;
	pos++;
	int cur = 0;
	int	filled = 0;
	int i,j;
	for (j = 1; j < n; ++j) {
		for (i = 0; i < j; ++i) {
			int bit;
			if (read_Matrix((struct Matrix*)G->A, i, j) == 1)
			{
				bit = 1;
			}
			else {
				bit = 0;
			}
			cur = (cur << 1) | bit;
			filled++;
			if (filled == 6) {
				char c = (char)(cur + 63);
				out[pos] = c;
				pos++;
				cur = 0;
				filled = 0;
			}
		}
	}
	if (filled > 0) {
		cur <<= (6 - filled);
		char c = (char)(cur + 63);
		out[pos] = c;
		pos++;
	}
	out[pos] = '\0';
	return 1;
}

void write_Graph_to_file(struct Graph* p)
{
	if (graphFile == NULL) 
	{
		return; 
	}
	fprintf(graphFile, "Graph %d vertices:\n", p->n);
	int i, j;
	for (i = 0; i < p->n; i++) {
		for (j = 0; j < p->n; j++) {
			fprintf(graphFile, "%d ", read_Matrix(p->A, i, j));
		}
		fprintf(graphFile, "\n");
	}
	fprintf(graphFile, "\n");
}