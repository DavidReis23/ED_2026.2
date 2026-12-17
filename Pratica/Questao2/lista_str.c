#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista_str.h"

typedef struct nos NoS;

struct nos {
    char* info;
    NoS* prox;
};

struct listas {
    NoS* prim;
};

static NoS* cria_no(const char* s, NoS* prox)
{
    NoS* p = (NoS*) malloc(sizeof(NoS));
    if (p == NULL) exit(1);
    p->info = (char*) malloc(strlen(s) + 1);
    if (p->info == NULL) exit(1);
    strcpy(p->info, s);
    p->prox = prox;
    return p;
}

ListaStr* lsts_cria(void)
{
    ListaStr* l = (ListaStr*) malloc(sizeof(ListaStr));
    if (l == NULL) exit(1);
    l->prim = NULL;
    return l;
}

void lsts_insere(ListaStr* l, const char* s)
{
    l->prim = cria_no(s, l->prim);
}

void lsts_imprime(ListaStr* l)
{
    for (NoS* p = l->prim; p != NULL; p = p->prox)
        printf("%s ", p->info);
    printf("\n");
}

void lsts_libera(ListaStr* l)
{
    NoS* p = l->prim;
    while (p != NULL) {
        NoS* t = p->prox;
        free(p->info);
        free(p);
        p = t;
    }
    free(l);
}

ListaStr* copia(ListaStr* l)
{
    ListaStr* nova = lsts_cria();
    NoS** fim = &nova->prim;
    for (NoS* p = l->prim; p != NULL; p = p->prox) {
        *fim = cria_no(p->info, NULL);
        fim = &(*fim)->prox;
    }
    return nova;
}

static NoS* copia_nos(NoS* p)
{
    if (p == NULL)
        return NULL;
    return cria_no(p->info, copia_nos(p->prox));
}

ListaStr* copia_rec(ListaStr* l)
{
    ListaStr* nova = lsts_cria();
    nova->prim = copia_nos(l->prim);
    return nova;
}
