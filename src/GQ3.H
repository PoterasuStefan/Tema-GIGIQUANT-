#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct StockList {
    char symbol [5];
    struct StockList *next;
    int id;
}StockList;

typedef struct TreeNode{
    StockList * stocks;
    struct TreeNode *left;
    struct TreeNode *right;
    int depth;
}TreeNode;



StockList * nodNou (char *sym);
TreeNode * createTreeNode(int d);
void insereazaActiune (TreeNode* root, char*simbol, double* preturiActiune, int nrZile, int input_id);
void printStock(FILE* fo, TreeNode *a,TreeNode *b, int target_id,int *first);
void parcurgere(FILE* fo, TreeNode *root, int target_id,int*first);
void parcurgereOglinda(FILE * fo, TreeNode* a,TreeNode* b,int target_id,int*first );
