#include "GQ1.H"

void addAtBeginning1 (Node1 **head, double v)
{
    Node1* newNode = (Node1*)malloc(sizeof(Node1));
    newNode->val=v;
    newNode->next= *head;
    *head = newNode;
}
void addAtEnd1(Node1**head, double v)
{
    if(*head==NULL) 
    {
      addAtBeginning1 (head, v);
      return;
    }
    Node1 * aux = *head;
    Node1 *newNode = (Node1*)malloc(sizeof(Node1));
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
double calculRandament(Node1 **head,int n)
{
    if(*head == NULL || n <= 1)
        return 0.0;
    double pretTrecut, rTotal = 0;
    Node1 *current = *head;
    if(current->next!=NULL)
    {
       pretTrecut=current->val;
       current=current->next;
    }
    while(current!=NULL)//calculam randamentul pentru toate nodurile
    {
        double pretCurent=current->val;
        double rCurent=(pretCurent-pretTrecut)/pretTrecut;
        rTotal+=rCurent;
        current->randament=rCurent;
        pretTrecut=pretCurent;
        current=current->next;
    }
    rTotal/=(n-1);//rTotal stocheaza acum randamentul mediu
    return rTotal;
}
double calculVolatilitate (Node1 *Head, int n, double R_mediu)//calculat dupa formula
{
    if(Head==NULL || n<=1)
        return 0;
    double V=0,sum=0;
    Node1 * aux=Head;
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
void deleteList(Node1 **head)
{
    Node1 *headcopy;
    while(*head!=NULL)
    {
        headcopy = (*head)->next;
        free(*head);
        *head=headcopy;
        
    }
    *head=NULL;
}