#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

typedef struct listano ListaNo;

struct lista {
    ListaNo* prim;
};

struct listano {
    int info;
    ListaNo* prox;
};

Lista* lst_cria(void)
{
    Lista* l = (Lista*) malloc(sizeof(Lista));
    if (l == NULL) exit(1);
    l->prim = NULL;
    return l;
}

void lst_libera(Lista* l)
{
    if (l->prim != NULL) {
        ListaNo* p = l->prim->prox;
        while (p != NULL && p != l->prim) {
            ListaNo* t = p->prox;
            free(p);
            p = t;
        }
        free(l->prim);
    }
    free(l);
}

void lst_insere(Lista* l, int v)
{
    ListaNo* novo = (ListaNo*) malloc(sizeof(ListaNo));
    if (novo == NULL) exit(1);
    novo->info = v;
    novo->prox = l->prim;
    l->prim = novo;
}

void lst_insere_ordenado(Lista* l, int v)
{
    ListaNo* ant = NULL;
    ListaNo* p = l->prim;
    while (p != NULL && p->info < v) {
        ant = p;
        p = p->prox;
    }
    ListaNo* novo = (ListaNo*) malloc(sizeof(ListaNo));
    if (novo == NULL) exit(1);
    novo->info = v;
    novo->prox = p;
    if (ant == NULL)
        l->prim = novo;
    else
        ant->prox = novo;
}

void lst_retira(Lista* l, int v)
{
    ListaNo* ant = NULL;
    ListaNo* p = l->prim;
    while (p != NULL && p->info != v) {
        ant = p;
        p = p->prox;
    }
    if (p != NULL) {
        if (ant == NULL)
            l->prim = p->prox;
        else
            ant->prox = p->prox;
        free(p);
    }
}

int lst_vazia(Lista* l)
{
    return l->prim == NULL;
}

int lst_pertence(Lista* l, int v)
{
    for (ListaNo* p = l->prim; p != NULL; p = p->prox)
        if (p->info == v)
            return 1;
    return 0;
}

void lst_imprime(Lista* l)
{
    for (ListaNo* p = l->prim; p != NULL; p = p->prox)
        printf("%d ", p->info);
    printf("\n");
}

void lst_imprime_circ(Lista* l)
{
    ListaNo* p = l->prim;
    if (p != NULL) do {
        printf("%d ", p->info);
        p = p->prox;
    } while (p != l->prim);
    printf("\n");
}

int comprimento(Lista* l)
{
    int n = 0;
    for (ListaNo* p = l->prim; p != NULL; p = p->prox)
        n++;
    return n;
}

int maiores(Lista* l, int x)
{
    int n = 0;
    for (ListaNo* p = l->prim; p != NULL; p = p->prox)
        if (p->info > x)
            n++;
    return n;
}

int ultimo(Lista* l)
{
    if (l->prim == NULL) {
        printf("Lista vazia.\n");
        exit(1);
    }
    ListaNo* p = l->prim;
    while (p->prox != NULL)
        p = p->prox;
    return p->info;
}

void retira_n(Lista* l, int x)
{
    ListaNo** p = &l->prim;
    while (*p != NULL) {
        if ((*p)->info == x) {
            ListaNo* t = *p;
            *p = t->prox;
            free(t);
        } else {
            p = &(*p)->prox;
        }
    }
}

Lista* separa(Lista* l, int x)
{
    Lista* nova = lst_cria();
    for (ListaNo* p = l->prim; p != NULL; p = p->prox) {
        if (p->info == x) {
            nova->prim = p->prox;
            p->prox = NULL;
            break;
        }
    }
    return nova;
}

Lista* merge(Lista* l1, Lista* l2)
{
    Lista* nova = lst_cria();
    ListaNo** fim = &nova->prim;
    ListaNo* a = l1->prim;
    ListaNo* b = l2->prim;
    while (a != NULL && b != NULL) {
        ListaNo* pa = a->prox;
        ListaNo* pb = b->prox;
        *fim = a;
        a->prox = b;
        fim = &b->prox;
        a = pa;
        b = pb;
    }
    *fim = (a != NULL) ? a : b;
    free(l1);
    free(l2);
    return nova;
}

void inverte(Lista* l)
{
    ListaNo* ant = NULL;
    ListaNo* p = l->prim;
    while (p != NULL) {
        ListaNo* prox = p->prox;
        p->prox = ant;
        ant = p;
        p = prox;
    }
    l->prim = ant;
}

void para_circular(Lista* l)
{
    if (l->prim == NULL)
        return;
    ListaNo* p = l->prim;
    while (p->prox != NULL)
        p = p->prox;
    p->prox = l->prim;
}
