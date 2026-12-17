#ifndef LISTA_STR_H
#define LISTA_STR_H

typedef struct listas ListaStr;

ListaStr* lsts_cria(void);
void lsts_insere(ListaStr* l, const char* s);
void lsts_imprime(ListaStr* l);
void lsts_libera(ListaStr* l);
ListaStr* copia(ListaStr* l);
ListaStr* copia_rec(ListaStr* l);

#endif
