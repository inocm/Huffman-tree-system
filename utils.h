#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct node {
    int frequency;
    char *name;
    struct node *left;
    struct node *right;
} Node;

typedef Node* TArb;

typedef struct {
    TArb *vect;
    int dim, nrElem;
} THeap;

THeap* AlocaHeap(int dim);
void Swap(TArb *a, TArb *b);
int Compare(TArb a, TArb b);
void InserareMinHeap(THeap* h, TArb nod);
TArb ExtrageMinHeap(THeap *h);
void AfisarePeNiveluri(TArb root, FILE *fout);
void DistrugeHeap(THeap **h);
void DistrugeArbore(TArb root);
void decodePath(const char *path, TArb root, FILE *out);
int cautaCodificare(TArb node, const char *target, char *path, int depth, char *result);
int esteInLista(const char *nume, char **lista, int n);
TArb gasesteLCA(TArb root, char **targets, int n, int *count);