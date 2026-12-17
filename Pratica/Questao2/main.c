#include <stdio.h>
#include "lista.h"
#include "lista_float.h"
#include "lista_str.h"
#include "lista2.h"
#include "lista_circ.h"

static Lista* monta(const int* v, int n)
{
    Lista* l = lst_cria();
    for (int i = n - 1; i >= 0; i--)
        lst_insere(l, v[i]);
    return l;
}

int main(void)
{
    int v[] = {3, 17, 5, 12, 1};
    Lista* l = monta(v, 5);
    printf("Lista: ");
    lst_imprime(l);
    printf("Ex 1 - comprimento: %d\n", comprimento(l));
    printf("Ex 2 - maiores que 4: %d\n", maiores(l, 4));
    printf("Ex 3 - ultimo: %d\n", ultimo(l));

    ListaF* f1 = lstf_cria();
    ListaF* f2 = lstf_cria();
    lstf_insere(f1, 2.5f);
    lstf_insere(f1, 1.5f);
    lstf_insere(f2, 4.5f);
    lstf_insere(f2, 3.5f);
    concatena(f1, f2);
    printf("Ex 4 - l1: ");
    lstf_imprime(f1);
    printf("Ex 4 - l2: ");
    lstf_imprime(f2);

    int w[] = {7, 2, 7, 7, 4, 7};
    Lista* r = monta(w, 6);
    retira_n(r, 7);
    printf("Ex 5 - sem o 7: ");
    lst_imprime(r);

    Lista* s = separa(l, 5);
    printf("Ex 6 - original: ");
    lst_imprime(l);
    printf("Ex 6 - nova: ");
    lst_imprime(s);

    Lista* m = merge(l, s);
    printf("Ex 7 - intercalada: ");
    lst_imprime(m);

    inverte(m);
    printf("Ex 8 - invertida: ");
    lst_imprime(m);

    ListaStr* t = lsts_cria();
    lsts_insere(t, "Carla");
    lsts_insere(t, "Bruno");
    lsts_insere(t, "Ana");
    ListaStr* c1 = copia(t);
    ListaStr* c2 = copia_rec(t);
    printf("Ex 9 - iterativa: ");
    lsts_imprime(c1);
    printf("Ex 9 - recursiva: ");
    lsts_imprime(c2);

    para_circular(m);
    printf("Ex 10 - circular: ");
    lst_imprime_circ(m);

    Lista2* d = lst2_cria();
    for (int i = 1; i <= 4; i++)
        lst2_insere_final(d, i * 10);
    retira_inicio(d);
    retira_final(d);
    printf("Ex 11 - restante: ");
    lst2_imprime(d);

    ListaCirc* c = lstc_cria();
    for (int i = 1; i <= 4; i++)
        lstc_insere(c, i);
    printf("Ex 12 - inseridos: ");
    lstc_imprime(c);
    lstc_retira(c, 1);
    lstc_retira(c, 3);
    printf("Ex 12 - apos retirar 1 e 3: ");
    lstc_imprime(c);

    lst_libera(m);
    lst_libera(r);
    lstf_libera(f1);
    lstf_libera(f2);
    lsts_libera(t);
    lsts_libera(c1);
    lsts_libera(c2);
    lst2_libera(d);
    lstc_libera(c);
    return 0;
}
