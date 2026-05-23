#include "GQ3.H"
int task3(int argc, char const *argv[])
{
    

    int valid=0;
    if(strstr(argv[1],"data11") || strstr(argv[1],"data12") || strstr(argv[1],"data13") || strstr(argv[1],"data14") || strstr(argv[1],"data15"))
        valid=1;
    if(!valid)
        return 0;

    //program
    char simboluri[10][5];
    double preturi[10][50];
    
    FILE *fi = fopen(argv[1], "r" );
    FILE *fo = fopen(argv[2], "w");
    if(fi==NULL || fo==NULL)
    { 
        if(fi) fclose(fi);
        if(fo) fclose(fo);
        printf("Nu se deschide");
        return 0;
    } 
    //fprintf(fo,"test\n");
    fflush(fo);
    //citire companii 
    char linie[1000];
    if(fgets(linie,sizeof(linie),fi)){
        const char *p = strtok(linie, ",\n\r ");
        int i=0;
        while(p!=NULL && i<10)
        {
            strncpy(simboluri[i],p,4);
            simboluri[i][4]='\0';
            p=strtok(NULL, ",\n\r ");
            i++;
        }
    }
    //citire preturi
    int zile = 0;
    while(fgets(linie, sizeof(linie), fi) && zile <50)
    {   int id=0;
        const char *p=strtok(linie,",\n\r ");
        while(p!=NULL&&id<10)
        {
            
            preturi[id][zile] = atof(p);
            p=strtok(NULL, ",\n\r");
            id++;
        }
        if(id>0)
            zile++;
    }

    TreeNode *root = createTreeNode(0);
    for(int i=0;i<10;i++)
    {
        insereazaActiune(root,simboluri[i],preturi[i],zile,i);
    }
    int first=1;
    for(int i=0;i<10;i++)//parcurgerea o facem de 10 ori pentru a afisa in ordinea corecta (puteam sa fac mai eficient dar din moment ce nu am adancime foarte mare a arborelui am lasat asa)
        parcurgereOglinda(fo,root->left,root->right,i,&first);
    deleteTree(root);

    fclose(fi);
    fclose(fo);
return 0;
}