#include <stdio.h>
#include <stdlib.h>
#include "lista2.h"

typedef struct listano2 ListaNo2;

struct listano2 {
    int info;
    ListaNo2* ant;
    ListaNo2* prox;
};

struct lista2 {
    ListaNo2* prim;
    ListaNo2* ult;
};

Lista2* lst2_cria(void)
{
    Lista2* l = (Lista2*) malloc(sizeof(Lista2));
    if (l == NULL) exit(1);
    l->prim = NULL;
    l->ult = NULL;
    return l;
}

void lst2_insere_final(Lista2* l, int v)
{
    ListaNo2* novo = (ListaNo2*) malloc(sizeof(ListaNo2));
    if (novo == NULL) exit(1);
    novo->info = v;
    novo->ant = l->ult;
    novo->prox = NULL;
    if (l->ult != NULL)
        l->ult->prox = novo;
    else
        l->prim = novo;
    l->ult = novo;
}

void lst2_imprime(Lista2* l)
{
    for (ListaNo2* p = l->prim; p != NULL; p = p->prox)
        printf("%d ", p->info);
    printf("\n");
}

void retira_inicio(Lista2* l)
{
    ListaNo2* p = l->prim;
    if (p == NULL)
        return;
    l->prim = p->prox;
    if (l->prim != NULL)
        l->prim->ant = NULL;
    else
        l->ult = NULL;
    free(p);
}

void retira_final(Lista2* l)
{
    ListaNo2* p = l->ult;
    if (p == NULL)
        return;
    l->ult = p->ant;
    if (l->ult != NULL)
        l->ult->prox = NULL;
    else
        l->prim = NULL;
    free(p);
}

void lst2_libera(Lista2* l)
{
    while (l->prim != NULL)
        retira_inicio(l);
    free(l);
}
