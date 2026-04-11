#include "GQ2.H"

void push (struct Node ** top, double v)
{
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
    if(newNode==NULL) return;
    newNode->val=v;
    newNode->next=*top;
    *top=newNode;
}

double pop (struct Node**top)
{
    if(*top == NULL) return -1;
    struct Node *temp=(*top);
    double aux  = temp->val;
    *top=(*top)->next;
    free(temp);
    return aux;

}

struct Node* citesteLista(FILE *fi)
{
    struct Node* stackTop = NULL;
    double v;
    long pos;
   while(1)
    {
        pos=ftell(fi);
        if(fscanf(fi,"%lf", &v)==1)
        {
            push(&stackTop,v);
        }else {
            fseek(fi,pos,SEEK_SET);
            break;
        }
       
    }
    return stackTop;
}
double profit(double a, double b, double c,char* oras1, char* oras2, char* oras3, char* oras_profitabil)
{
    if(a!=b)
    {
        if(a>b)
        {
            strcpy(oras_profitabil,oras1);
            return a-b;
        }
        else if (b>a)
        {
            strcpy(oras_profitabil,oras2);
            return b-a;
        }
    }
    else if(a!=c)
    {
        if(a>c)
        {
            strcpy(oras_profitabil,oras1);
            return a-c;
        }
        else if (c>a)
        {
            strcpy(oras_profitabil,oras3);
            return c-a;
        }
    }
    else if(b!=c)
    {
        if(b>c)
        {
             strcpy(oras_profitabil,oras2);
            return b-c;
        }
        else if (c>b)
        {
            strcpy(oras_profitabil,oras3);
            return c-b;
        }
    }
}