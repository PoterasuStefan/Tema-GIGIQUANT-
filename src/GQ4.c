#include "GQ4.H"

int task4(int argc, char const *argv[])
{
    //Verificam daca fisierele sunt cele bune
    int valid=0;
    if(strstr(argv[1],"data16") || strstr(argv[1],"data17") || strstr(argv[1],"data18") || strstr(argv[1],"data19") || strstr(argv[1],"data20"))
        valid=1;
    if(!valid)
        return 0;
    int n,i,k;
    double d,P_start, P_target;
    FILE *fi = fopen(argv[1], "r" );
    FILE *fo = fopen(argv[2], "w");
    if(fi==NULL || fo==NULL)
    { 
        if(fi) fclose(fi);
        if(fo) fclose(fo);
        printf("Nu se deschide");
        return 0;
    }  
    if(fscanf(fi,"%d",&n)!=1 || fscanf(fi,"%lf",&d)!=1 || fscanf(fi,"%d",&k)!=1 || fscanf(fi,"%lf",&P_start)!=1 || fscanf(fi,"%lf",&P_target)!=1 )
    {
        fclose(fi);
        fclose(fo);
        return 0;
    }
    double vector[1000];
    
    for(i=0;i<n;i++)
    {
        if(fscanf(fi,"%lf",&vector[i])!=1)
            return -1;
    }
    IntervalNode *headInterval=NULL;
    Sort_Interval(vector,n,d,&headInterval,P_start,P_target);//construim intervalele de pret
    fractie T[50][50];//matricea de tranzitie (o construim mai jos in matrice() )
    int stari = Matrice(vector,n,T,headInterval);//k = Numarul de noduri 
    Markov(stari,T,headInterval,P_start,P_target,k,fo);//calculam probabilitatea ca actiunea sa ajunga din P_start in P_target
    sterge(headInterval);
    fclose(fi);
    fclose(fo);




return 0;}