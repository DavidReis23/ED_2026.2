#ifndef LISTA_FLOAT_H
#define LISTA_FLOAT_H

typedef struct listaf ListaF;

ListaF* lstf_cria(void);
void lstf_insere(ListaF* l, float v);
void lstf_imprime(ListaF* l);
void lstf_libera(ListaF* l);
void concatena(ListaF* l1, ListaF* l2);

#endif
