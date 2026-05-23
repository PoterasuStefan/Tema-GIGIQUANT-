#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

struct ElemInterval
{
    struct ElemInterval *next;
    double inceput,sfarsit;
};
typedef struct ElemInterval IntervalNode;
struct f{//structura pt fractie
    long numitor, numarator;
};
typedef struct f fractie ;
void Sort_Interval(const double v[], int n,double d,IntervalNode**head,double p_start, double p_target);
int Matrice(const double v[], int n, fractie T[][50], IntervalNode *head);
void Markov(int k,fractie T[][50], IntervalNode *head, double P_start, double P_target, int zile_k, FILE *fo);
void sterge(IntervalNode *headInterval);
