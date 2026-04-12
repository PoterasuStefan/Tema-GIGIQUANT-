#include "GQ2.H"

int task2(int argc, char const *argv[])
{
    //Verificam daca fisierele sunt cele bune
    int valid=0;
    if(strstr(argv[1],"data6") || strstr(argv[1],"data7") || strstr(argv[1],"data8") || strstr(argv[1],"data9") || strstr(argv[1],"data10"))
        valid=1;
    if(!valid)
        return 0;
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

    int i=0;
    char oras_profitabil[20];
    
    while(stackTop1!=NULL && stackTop2!=NULL && stackTop3!=NULL )
    {
        
        i++;//nr zilei
        double a=pop(&stackTop1);
        double b=pop(&stackTop2);
        double c=pop(&stackTop3);
        if((a==b && b !=c) || (a==c && c!=b) || (b==c && c!=a))
        {
            double profit_zilnic=profit(a,b,c,name1,name2,name3,oras_profitabil);
            fprintf (fo,"ziua %i - %.2lf - %s\n",i,profit_zilnic,oras_profitabil);
        }
    }
           
        
    deleteStack(&stackTop1);
    deleteStack(&stackTop3);
    deleteStack(&stackTop2);

    fclose(fi);
    fclose(fo);
    return 0;
}