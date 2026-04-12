#include "GQ1.H"

void addAtBeginning (Node **head, double v)
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->val=v;
    newNode->next= *head;
    *head = newNode;
}
void addAtEnd(Node**head, double v)
{
    if(*head==NULL) 
    {
      addAtBeginning (head, v);
      return;
    }
    Node * aux = *head;
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->val=v;
    newNode->next=NULL;
    while(aux->next!=NULL)
        aux=aux->next;
    aux->next= newNode;
}
double trunchiere(double x)
{
    return trunc (x*1000.0)/1000.0;
}
double calculRandament(Node **head,int n)
{
    if(*head == NULL || n <= 1)
        return 0.0;
    double pretTrecut, rTotal = 0;
    Node *current = *head;
    if(current->next!=NULL)
    {
       pretTrecut=current->val;
       current=current->next;
    }
    while(current!=NULL)
    {
        double pretCurent=current->val;
        double rCurent=(pretCurent-pretTrecut)/pretTrecut;
        rTotal+=rCurent;
        current->randament=rCurent;
        pretTrecut=pretCurent;
        current=current->next;
    }
    rTotal/=(n-1);
    return rTotal;
}
double calculVolatilitate (Node *Head, int n, double R_mediu)
{
    if(Head==NULL || n<=1)
        return 0;
    double V=0,sum=0;
    Node * aux=Head;
    if(aux->next!=NULL)
        aux=aux->next;
    while(aux!=NULL)
    {
        sum+=(aux->randament-R_mediu)*(aux->randament-R_mediu);
        aux=aux->next;
    }
    sum/=(n-1);
    V=sqrt(sum);
    return V;
}
void deleteList(Node **head)
{
    Node *headcopy;
    while(*head!=NULL)
    {
        headcopy = (*head)->next;
        free(*head);
        *head=headcopy;
        
    }
    *head=NULL;
}