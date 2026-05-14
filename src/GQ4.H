#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

struct Elem{
    struct Elem *next;
    float procent;
    int val;
};
typedef struct Elem Node;
struct ElemInterval
{
    struct ElemInterval *next;
    double inceput,sfarsit;
    int valori[10];
};
typedef struct ElemInterval IntervalNode;
struct f{
    long numitor, numarator;
};
typedef struct f fractie ;
void Sort_Interval(double v[], int n,double d,IntervalNode**head,double p_start, double p_target);
/*
void addAtBeginning (IntervalNode **head, int a, int b);
void addAtEnd (IntervalNode**head, int a,int b);
*/
int Matrice(double v[], int n, fractie T[][50], IntervalNode *head);
void Markov(int k,fractie T[][50], IntervalNode *head, double P_start, double P_target, int zile_k, FILE *fo);