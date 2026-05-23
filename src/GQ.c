#include "GQ1.H"

int task1(int argc, char const *argv[])
{
    //Verificam daca fisierele sunt cele bune
    int valid=0;
    if(strstr(argv[1],"data1") || strstr(argv[1],"data2") || strstr(argv[1],"data3") || strstr(argv[1],"data4") || strstr(argv[1],"data5"))
        valid=1;
    if(!valid)
        return 0;
    int n,i;
    double val,randament,volatilitate;
    Node1 * head=NULL;
    FILE *fi = fopen(argv[1], "r" );
    FILE *fo = fopen(argv[2], "w");
    if(fi==NULL || fo==NULL)
    { 
        if(fi) fclose(fi);
        if(fo) fclose(fo);
        printf("Nu se deschide");
        return 0;
    }  
    if(fscanf(fi,"%d",&n)!=1)
    {
        fclose(fi);
        fclose(fo);
        return 0;
    }

    for(i=0;i<n;i++)
    {
        if(fscanf(fi,"%lf",&val)==1)
        addAtEnd1(&head, val);
    }
    randament = calculRandament(&head,n);
    volatilitate=calculVolatilitate (head,n,randament);
    double Sharpe = randament/volatilitate;
    //trunchiere
    randament=trunchiere(randament);
    volatilitate=trunchiere(volatilitate);
    Sharpe=trunchiere(Sharpe);
    fprintf (fo, "%.3lf\n",randament);
    fprintf (fo,"%.3lf\n",volatilitate);
    fprintf (fo,"%.3lf\n",Sharpe);
    deleteList(&head);
    fclose(fi);
    fclose(fo);
    head=NULL;
    return 0;
}