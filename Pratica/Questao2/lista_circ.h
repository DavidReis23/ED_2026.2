#ifndef LISTA_CIRC_H
#define LISTA_CIRC_H

typedef struct listacirc ListaCirc;

ListaCirc* lstc_cria(void);
void lstc_insere(ListaCirc* l, int v);
void lstc_retira(ListaCirc* l, int v);
void lstc_imprime(ListaCirc* l);
void lstc_libera(ListaCirc* l);

#endif
