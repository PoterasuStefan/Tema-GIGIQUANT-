#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
struct Elem{
        double val;
        double randament;
        struct Elem* next;
};
typedef struct Elem Node;

void addAtBeginning (Node **head, double v);
void addAtEnd(Node**head, double v);
void print (Node *head);
double calculRandament(Node **head,int n);
double calculVolatilitate (Node *Head, int n, double R_mediu);
double trunchiere(double x);
void deleteList(Node **head);