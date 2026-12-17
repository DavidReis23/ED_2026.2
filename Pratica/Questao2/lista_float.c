#include <stdio.h>
#include <stdlib.h>
#include "lista_float.h"

typedef struct nof NoF;

struct nof {
    float info;
    NoF* prox;
};

struct listaf {
    NoF* prim;
};

ListaF* lstf_cria(void)
{
    ListaF* l = (ListaF*) malloc(sizeof(ListaF));
    if (l == NULL) exit(1);
    l->prim = NULL;
    return l;
}

void lstf_insere(ListaF* l, float v)
{
    NoF* novo = (NoF*) malloc(sizeof(NoF));
    if (novo == NULL) exit(1);
    novo->info = v;
    novo->prox = l->prim;
    l->prim = novo;
}

void lstf_imprime(ListaF* l)
{
    for (NoF* p = l->prim; p != NULL; p = p->prox)
        printf("%.1f ", p->info);
    printf("\n");
}

void lstf_libera(ListaF* l)
{
    NoF* p = l->prim;
    while (p != NULL) {
        NoF* t = p->prox;
        free(p);
        p = t;
    }
    free(l);
}

void concatena(ListaF* l1, ListaF* l2)
{
    NoF** p = &l1->prim;
    while (*p != NULL)
        p = &(*p)->prox;
    *p = l2->prim;
    l2->prim = NULL;
}
