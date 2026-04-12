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
   while(1)
    {
        long pos=ftell(fi);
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
double profit(double a, double b, double c,const char* oras1,const char* oras2,const char* oras3, char* oras_profitabil)
{

    if((a>b && a>c) || (a<b && b==c))
    {
        strcpy(oras_profitabil,oras1);
        return fabs(a-b);
    }
    if(b>a && b>c || (b<a && a==c))
    {
        strcpy(oras_profitabil,oras2);
        return fabs(b-a);
    }
    if(c>a && c>b || (c<b && a==b))
    {
        strcpy(oras_profitabil,oras3);
        return fabs(c-b);
    } 
    return 0.0; //aici am facut asa doar pt style dar nu se va ajunge niciodata teoretic   
}


void deleteStack(struct Node**top){
    while ((*top)!=NULL)
    {
        struct Node *temp=*top;
        *top=(*top)->next;
        free(temp);
    }
}