#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vetor.h"

struct vetordin {
    int n;
    int nmax;
    Aluno *v;
};

VetorDin *vd_cria(void)
{
    VetorDin *vd = malloc(sizeof(VetorDin));
    if (vd == NULL) exit(1);
    vd->n = 0;
    vd->nmax = 4;
    vd->v = malloc(vd->nmax * sizeof(Aluno));
    if (vd->v == NULL) exit(1);
    return vd;
}

static void vd_realoca(VetorDin *vd, int nova_capacidade)
{
    Aluno *novo = realloc(vd->v, nova_capacidade * sizeof(Aluno));
    if (novo == NULL) {
        printf("Memoria insuficiente.\n");
        exit(1);
    }
    vd->v = novo;
    vd->nmax = nova_capacidade;
}

void vd_insere(VetorDin *vd, Aluno a)
{
    if (vd->n == vd->nmax)
        vd_realoca(vd, 2 * vd->nmax);
    vd->v[vd->n] = a;
    vd->n++;
}

int vd_tamanho(const VetorDin *vd)
{
    return vd->n;
}

Aluno vd_acessa(const VetorDin *vd, int i)
{
    if (i < 0 || i >= vd->n) {
        printf("Indice invalido.\n");
        exit(1);
    }
    return vd->v[i];
}

int vd_remove(VetorDin *vd, const char *matricula)
{
    for (int i = 0; i < vd->n; i++) {
        if (strcmp(vd->v[i].matricula, matricula) == 0) {
            for (int j = i; j < vd->n - 1; j++)
                vd->v[j] = vd->v[j + 1];
            vd->n--;
            if (vd->nmax > 1 && 2 * vd->n < vd->nmax)
                vd_realoca(vd, vd->nmax / 2);
            return i;
        }
    }
    return -1;
}

int vd_busca(const VetorDin *vd, const char *nome)
{
    for (int i = 0; i < vd->n; i++)
        if (strcmp(vd->v[i].nome, nome) == 0)
            return i;
    return -1;
}

void vd_libera(VetorDin *vd)
{
    free(vd->v);
    free(vd);
}
