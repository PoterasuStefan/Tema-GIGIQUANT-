#include "GQ2.H"

int main(int argc, char const *argv[])
{
    
    //Verificari fisiere
    FILE *fi = fopen(argv[1], "r" );
    FILE *fo = fopen(argv[2], "w");
    if(fi==NULL || fo==NULL)
    { 
        if(fi) fclose(fi);
        if(fo) fclose(fo);
       //printf("Nu se deschide");
        return 0;
    }
    //fprintf (fo,"salut");  
    char name1[20], name2[20], name3[20];
    int k1,k2,k3;
    //CITIRE STACKS
    if(fgets(name1, sizeof(name1),fi) ==NULL)
    {
        fclose(fi);
        fclose(fo);
        return 0;
    } name1[strcspn(name1, "\r\n")]=0;
    //fprintf (fo,"%s",name1); afisare ca sa testez
    P1* stackTop1=citesteLista(fi);
    fscanf(fi, " ");//spatiu gol
    if(fgets(name2, sizeof(name2),fi) ==NULL)
    {
        
        fclose(fi);
        fclose(fo);
        return 0;
    }name2[strcspn(name2, "\r\n")]=0;
    P2* stackTop2=citesteLista(fi);
    fscanf(fi, " ");//spatiu gol
    if(fgets(name3, sizeof(name3),fi) ==NULL)
    {    
        fclose(fi);
        fclose(fo);
        return 0;
    }name3[strcspn(name3, "\r\n")]=0;
    P3* stackTop3=citesteLista(fi);
    fscanf(fi, " ");//spatiu gol

    int ok=1,i=0;
    double a,b,c,profit_zilnic;
    char oras_profitabil[20];
    
    while(stackTop1!=NULL && stackTop2!=NULL && stackTop3!=NULL )
    {
        
        i++;//nr zilei
        a=pop(&stackTop1);
        b=pop(&stackTop2);
        c=pop(&stackTop3);
        if((a==b && b !=c) || (a==c && c!=b) || (b==c && c!=a))
        {
            profit_zilnic=profit(a,b,c,name1,name2,name3,oras_profitabil);
            fprintf (fo,"ziua %i - %.2lf - %s\n",i,profit_zilnic,oras_profitabil);
        }
    }
           
        

    fclose(fi);
    fclose(fo);
    return 0;
}