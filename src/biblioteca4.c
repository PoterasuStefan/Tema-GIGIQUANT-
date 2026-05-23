#include "GQ4.H"
long cmmdc (long a, long b)
{
    if(a<0) a =-a;
    if(b<0) b=-b;
    while (b!=0)
    {
        long r=a%b;
        a=b;
        b=r;
    }
    return a;
}
fractie simplificata (fractie a)
{
    if(a.numarator == 0)
    {
        a.numitor=1;
        return a;
    }
    long d = cmmdc(a.numarator, a.numitor);
    a.numarator/=d;
    a.numitor/=d;
    return a;
}
fractie inmulteste (fractie a, fractie b)
{
    fractie rez;
    rez.numarator = a.numarator * b.numarator;
    rez.numitor=a.numitor * b.numitor;
    return simplificata(rez);
}
fractie aduna(fractie a, fractie b)
{
    fractie rez;
    if(a.numarator == 0) return simplificata(b);
    if(b.numarator == 0) return simplificata(a);
    long d=cmmdc(a.numitor, b.numitor);
    long numitor_comun = (a.numitor/d) * b.numitor;
    rez.numitor=numitor_comun;
    rez.numarator=a.numarator * (numitor_comun / a.numitor) + b.numarator * (numitor_comun / b.numitor);
    return simplificata(rez);
}
/*
void stege_val_vector(int v[],int poz,int *n)
{
    int aux=*n;
    aux+=2;
    for(int i=poz;i<aux;i++)
    {
        v[i]=v[i+1];    
    }
    (*n)--;
}
*/
void addAtBeginning (IntervalNode **head, double a, double b)
{
    IntervalNode* newNode = (IntervalNode*)malloc(sizeof(IntervalNode));
    newNode->inceput=a;
    newNode->sfarsit=b;
    newNode->next=*head;
    *head=newNode;
}
void addAtEnd (IntervalNode**head, double a,double b){
    if(*head==NULL) addAtBeginning(head,a,b);
    else
    {
        IntervalNode *aux=*head;
        IntervalNode *newNode=(IntervalNode*)malloc(sizeof(IntervalNode));
        newNode->inceput=a;
        newNode->sfarsit=b;
        while(aux->next!=NULL) aux=aux->next;
        aux->next=newNode;
        newNode->next=NULL;
    }
}

void sterge(IntervalNode *headInterval)
{
    IntervalNode *aux_free;
    while(headInterval!=NULL)
    {
        aux_free=headInterval;
        headInterval=headInterval->next;
        free(aux_free);
    }
}

void Sort_Interval(const double v[], int n,double d,IntervalNode**head,double p_start, double p_target)
{
    int i;
    double min=v[0],max=v[0];
    //setam intervale
    for(i=0;i<n+2;i++)//am pus n+2 ca sa nu mai fac verificarile manuale mai jos
    {
        if(v[i]<min)
            min=v[i];
        if(v[i]>max)
            max=v[i];
    }/*
    if (p_start < min) min = p_start;
    if (p_start > max) max = p_start;
    if (p_target < min) min = p_target;
    if (p_target > max) max = p_target;*/
    double x = min;
    while(x<max)//facem intervalele
    {
        addAtEnd(head,x,x+d);
        x+=d;
    }
    IntervalNode *prev=NULL;
    IntervalNode* curr=*head;
    while(curr!=NULL)
    {
        int ok=0;
        for(i=0;i<n;i++)
        {
            if(v[i]>curr->inceput && v[i]<curr->sfarsit)
                ok=1;
        }
        if(ok==0)//stergem intervalul daca e gol
        {
            IntervalNode *deSters=curr;
            if(prev== NULL)
            {
                *head=curr->next;
                curr=*head;
            }
            else {
                prev->next=curr->next;
                curr=curr->next;
            }
            free(deSters);
        }
        else
        {
            prev=curr;
            curr=curr->next;
        }
    }
}
int Matrice(const double v[], int n, fractie T[][50], IntervalNode *head)
{
    int i,j,k=0;
    int countT[50][50] = {0};//matricea de stari

    IntervalNode *aux =head;
    while(aux!=NULL)//calculam k = nr intervale
    {
        k++;
        aux=aux->next;
    }
   
    for(i=0;i<n-1;i++)
    {
        aux=head;
        int stare_curent=-1;
        int stare_urmatoare=-1;
        int index=0;
        while(aux!=NULL)//cautam legaturi(muchii)
        {
            if(v[i]>=aux->inceput&&v[i]<aux->sfarsit)
            {
                stare_curent=index;
            }  
            if(v[i+1]>=aux->inceput && v[i+1]<aux->sfarsit)
            {
                stare_urmatoare=index;
            }
            aux=aux->next;
            index++;
        }
        if(stare_curent !=-1 && stare_urmatoare !=-1)//cand avem o legatura o trecem in matrice
            countT[stare_curent][stare_urmatoare]++;
    }
    for(i=0;i<k;i++)//calculam probabilitatea
    {
        long total_iesiri=0;
        for(j=0;j<k;j++)
            total_iesiri+=countT[i][j];
        for(j=0;j<k;j++)
        {
            if(total_iesiri>0)
            {
                T[i][j].numarator=countT[i][j];
                T[i][j].numitor=total_iesiri;
                T[i][j]=simplificata(T[i][j]);
            }
            else 
            {
                T[i][j].numarator=0;
                T[i][j].numitor=1;
            }
        }
    }
    return k;//returnam nr de stari

}
void Markov(int k,fractie T[][50], IntervalNode *head, double P_start, double P_target, int zile_k, FILE *fo)
{
    int id_start=-1;
    int id_target=-1;
    IntervalNode *aux=head;
    int i=0;
    while(aux!=NULL)//cautam id-ul P_start si P_target
    {
        if(P_start >= aux->inceput && P_start < aux->sfarsit)
            id_start=i;
        if(P_target >=aux->inceput && P_target< aux->sfarsit) id_target=i;
        aux=aux->next;
        i++;
    }
    fractie stare_curenta[50], stare_urmatoare[50];
    //toate nodurile le facem 0/1 cu exceptia P_start
    for(i =0; i<k;i++)//initializam cu 0/1 vectorul de stari
    {
        stare_curenta[i].numarator=0;
        stare_curenta[i].numitor=1;
    }
    if(id_start!=-1)
        stare_curenta[id_start].numarator=1;//incepem cu 100%

    for(int zi=1; zi<=zile_k;zi++)//parcurgerea
    {
        //afisam starea 
        if(id_target != -1)
        {
            if (stare_curenta[id_target].numarator == 0) {
                fprintf(fo, "0\n");
            } else if (stare_curenta[id_target].numitor == 1) {
                fprintf(fo, "%ld\n", stare_curenta[id_target].numarator);
            } else if(zi<zile_k){
                fprintf(fo, "%ld/%ld\n", stare_curenta[id_target].numarator, stare_curenta[id_target].numitor);
            }
            else
                fprintf(fo, "%ld/%ld", stare_curenta[id_target].numarator, stare_curenta[id_target].numitor);

        }
        else fprintf(fo, "0\n");
        
        //calculul pt urmatoarea zi
        
        for(i=0;i<k;i++)//resetam probabilitatea zilelor
        {
            stare_urmatoare[i].numarator=0;
            stare_urmatoare[i].numitor=1;
        }
        
        for(int dest_j=0; dest_j<k; dest_j++)//j destinatia 
        {
            for(int stare_i=0; stare_i<k; stare_i++)
            {
                if (stare_curenta[stare_i].numarator > 0 && T[stare_i][dest_j].numarator > 0) {
                        //probabilitatea destinatiei j = suma probabilitatilor de a fi in starea i * T[i][j]
                        fractie prob_tranzitie = inmulteste(stare_curenta[stare_i], T[stare_i][dest_j]);
                        stare_urmatoare[dest_j] = aduna(stare_urmatoare[dest_j], prob_tranzitie);
                    }
            }
        }
        //trecem la ziua urmatoare
        for(i=0;i<k;i++)
        {
            stare_curenta[i]=stare_urmatoare[i];
        }
        //fprintf(fo, "%ld/%ld\n",stare_curenta[id_target].numarator,stare_curenta[id_target].numitor);
    }
}