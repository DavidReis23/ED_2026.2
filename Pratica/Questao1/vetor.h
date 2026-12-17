#ifndef VETOR_H
#define VETOR_H

typedef struct {
    char nome[81];
    char matricula[21];
    float nota;
} Aluno;

typedef struct vetordin VetorDin;

VetorDin *vd_cria(void);
void vd_insere(VetorDin *vd, Aluno a);
int vd_tamanho(const VetorDin *vd);
Aluno vd_acessa(const VetorDin *vd, int i);
int vd_remove(VetorDin *vd, const char *matricula);
int vd_busca(const VetorDin *vd, const char *nome);
void vd_libera(VetorDin *vd);

#endif