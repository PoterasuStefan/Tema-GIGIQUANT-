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
    Node * aux = *head;
    Node *newNode = (Node*)malloc(sizeof(Node));
    if(*head==NULL) addAtBeginning (&*head, v);
    else {
        while(aux->next!=NULL)
            aux=aux->next;
        aux->next= newNode;
        newNode->next=NULL;
    }
}
void print (Node *head)
{
    while(head!=NULL)
    {
        printf("%lf, %lf \n",head->val, head->randament);
        head=head->next;
    }
}

//

double calculRandament(Node **head,int n)
{
    if(*head == NULL || n <= 1)
        return 0.0;

    double pretCurent, pretTrecut, rCurent, rTotal = 0;
    Node *current = *head;
    if(current->next!=NULL)
    {
        pretTrecut=current->val;
       current=current->next;
    }
    while(current!=NULL)
    {
        pretCurent=current->val;
        rCurent=(pretCurent-pretTrecut)/pretTrecut;
        rTotal+=rCurent;
        current->randament=rCurent;
        pretTrecut=pretCurent;
        //if(current->next!= NULL)
        current=current->next;
    }
    rTotal/=n;
    return rTotal;
}
double calculVolatilitate (Node *Head, int n, double R_mediu)
{
    if(Head==NULL || n<=1)
        return 0;
    double V=0,i,sum=0;
    Node * aux=Head;
    while(aux!=NULL)
    {
        sum+=(aux->randament-R_mediu)*(aux->randament-R_mediu);
        aux=aux->next;
    }
    sum/=n;
    V=sqrt(sum);
    return V;
}
