#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
struct Node
{
    double val;
    struct Node* next;
};
typedef struct Node P1;
typedef struct Node P2;
typedef struct Node P3;



void push (struct Node ** top, double v);
double pop (struct Node**top);
struct Node* citesteLista(FILE *fi);
double profit(double a, double b, double c,const char* oras1,const char* oras2,const char* oras3, char* oras_profitabil);
void deleteStack(struct Node**top);