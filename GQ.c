#include "GQ1.H"

int main()
{
    int n,i;
    double val,randament,volatilitate;
    Node * head=NULL;
    printf("Introduceti numarul de observatii");
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        printf("introduceti valoarea pentru nodul %d: ",i);
        scanf("%lf",&val);
        addAtBeginning(&head, val);
    }
    randament = calculRandament(&head,n);
    //print(head);
    printf(" randament mediu : %.3lf \n",randament);
    volatilitate=calculVolatilitate (head,n,randament);
    printf(" volatilitate : %.3lf \n",volatilitate);
    double Sharpe = randament/volatilitate;
    printf(" Sharpe ratio : %.3lf \n",Sharpe);
    return 0;
}