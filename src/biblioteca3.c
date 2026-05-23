#include "GQ3.H"

StockList * nodNou (const char *sym)
{
    StockList* newNode = (StockList*)malloc(sizeof(StockList));
    strcpy(newNode->symbol,sym);
    newNode->next=NULL;
    newNode->id=0;

    return newNode;
}
TreeNode * createTreeNode(int d)
{
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->stocks=NULL;
    newNode->left=newNode->right=NULL;
    newNode->depth=d;
    return newNode;
}

void insereazaActiune (TreeNode* root,const char*simbol, const double* preturiActiune, int nrZile,int input_id)
{
    TreeNode* current =root;
    for(int i=1; i<nrZile; i++)
    {
        if(preturiActiune[i]<preturiActiune[i-1])
        {
            //stanga
            if(current->left==NULL) current->left = createTreeNode(i);
              current=current->left;
        }
        else {
            //dreapta
            if(current->right==NULL) current->right=createTreeNode(i);
             current=current->right;
        }
    } 
    StockList*Node =nodNou(simbol);
    Node->id=input_id;
    if(current->stocks == NULL) {//daca nu avem deja stocks in lista, noul nod devine capul listei
        current->stocks = Node;
    } else {//traversam si o punem la sfarist
        StockList* temp = current->stocks;
        while(temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = Node;
    }
}

void printStock(FILE* fo, TreeNode *a,TreeNode *b,int target_id,int *first)
{
    if(a==NULL || b==NULL) return;
    StockList* aCurrent= a->stocks;
    while(aCurrent!=NULL)
        {
            StockList* bCurrent= b->stocks;
            while(bCurrent!=NULL)
            {
                int id_min;
                const char* symb_min, *symb_max;
                //ordornare alfabetica
                if(aCurrent->id<bCurrent->id )
                {
                    id_min=aCurrent->id;
                    symb_min=aCurrent->symbol;
                    symb_max=bCurrent->symbol;
                }
                else
                {
                    id_min=bCurrent->id;
                    symb_min=bCurrent->symbol;
                    symb_max=aCurrent->symbol;
                }
                if(id_min==target_id)//daca e id-ul cautat afisam perechea
                {
                    if(*first==1)
                    {
                        fprintf(fo,"%s-%s",symb_min,symb_max);
                        *first=0;
                    }
                    else fprintf(fo,"\n%s-%s",symb_min,symb_max);

                }

                bCurrent=bCurrent->next;
            }
            aCurrent=aCurrent->next;
        }
}
void parcurgereOglinda(FILE * fo, TreeNode* a,TreeNode* b,int target_id,int *first )
{
    if(a==NULL || b==NULL)return;
    if(a->left == NULL && a->right == NULL && b->left==NULL && b->right==NULL)
    {
        printStock(fo,a,b,target_id,first);
        return;
    }
    parcurgereOglinda(fo,a->left, b->right,target_id,first);
    parcurgereOglinda(fo, a->right,b->left,target_id,first);
}


void deleteTree(TreeNode* root)
{
    if(root==NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    StockList* currentStock=root->stocks;
    while(currentStock!=NULL)
    {
        StockList* nextStock=currentStock->next;
        free(currentStock);
        currentStock=nextStock;
    }
    free(root);
}