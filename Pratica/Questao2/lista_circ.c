#include <stdio.h>
#include <stdlib.h>
#include "lista_circ.h"

typedef struct noc NoC;

struct noc {
    int info;
    NoC* ant;
    NoC* prox;
};

struct listacirc {
    NoC* prim;
};

ListaCirc* lstc_cria(void)
{
    ListaCirc* l = (ListaCirc*) malloc(sizeof(ListaCirc));
    if (l == NULL) exit(1);
    l->prim = NULL;
    return l;
}

void lstc_insere(ListaCirc* l, int v)
{
    NoC* novo = (NoC*) malloc(sizeof(NoC));
    if (novo == NULL) exit(1);
    novo->info = v;
    if (l->prim == NULL) {
        novo->ant = novo;
        novo->prox = novo;
        l->prim = novo;
    } else {
        novo->prox = l->prim;
        novo->ant = l->prim->ant;
        novo->ant->prox = novo;
        l->prim->ant = novo;
    }
}

static void remove_no(ListaCirc* l, NoC* p)
{
    if (p->prox == p) {
        l->prim = NULL;
    } else {
        p->ant->prox = p->prox;
        p->prox->ant = p->ant;
        if (p == l->prim)
            l->prim = p->prox;
    }
    free(p);
}

void lstc_retira(ListaCirc* l, int v)
{
    NoC* p = l->prim;
    if (p != NULL) do {
        if (p->info == v) {
            remove_no(l, p);
            return;
        }
        p = p->prox;
    } while (p != l->prim);
}

void lstc_imprime(ListaCirc* l)
{
    NoC* p = l->prim;
    if (p != NULL) do {
        printf("%d ", p->info);
        p = p->prox;
    } while (p != l->prim);
    printf("\n");
}

void lstc_libera(ListaCirc* l)
{
    while (l->prim != NULL)
        remove_no(l, l->prim);
    free(l);
}
