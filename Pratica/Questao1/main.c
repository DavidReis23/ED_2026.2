#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vetor.h"

static void ler_texto(const char *msg, char *destino, int tam)
{
    printf("%s", msg);
    if (fgets(destino, tam, stdin) == NULL)
        exit(0);          
    if (strchr(destino, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    destino[strcspn(destino, "\n")] = '\0';
}

static void mostrar(Aluno a)
{
    printf("Nome: %s | Matricula: %s | Nota: %.2f\n",
           a.nome, a.matricula, a.nota);
}

static void inserir(VetorDin *vd)
{
    Aluno a;
    char linha[32];
    ler_texto("Nome: ", a.nome, sizeof a.nome);
    ler_texto("Matricula: ", a.matricula, sizeof a.matricula);
    do {
        ler_texto("Nota final: ", linha, sizeof linha);
    } while (sscanf(linha, "%f", &a.nota) != 1);
    vd_insere(vd, a);
}

static void listar(const VetorDin *vd)
{
    if (vd_tamanho(vd) == 0)
        printf("Nenhum aluno cadastrado.\n");
    for (int i = 0; i < vd_tamanho(vd); i++)
        mostrar(vd_acessa(vd, i));
}

int main(void)
{
    VetorDin *vd = vd_cria();
    char texto[81];
    int opcao;

    do {
        printf("\n1. Inserir aluno\n2. Listar alunos\n"
               "3. Remover por matricula\n4. Buscar por nome\n5. Sair\n");
        ler_texto("Opcao: ", texto, sizeof texto);
        if (sscanf(texto, "%d", &opcao) != 1)
            opcao = 0;

        switch (opcao) {
        case 1:
            inserir(vd);
            break;
        case 2:
            listar(vd);
            break;
        case 3:
            ler_texto("Matricula a remover: ", texto, sizeof texto);
            if (vd_remove(vd, texto) != -1)
                printf("Aluno removido com sucesso.\n");
            else
                printf("Aluno nao encontrado.\n");
            break;
        case 4: {
            ler_texto("Nome a buscar: ", texto, sizeof texto);
            int i = vd_busca(vd, texto);
            if (i != -1)
                mostrar(vd_acessa(vd, i));
            else
                printf("Aluno nao encontrado.\n");
            break;
        }
        case 5:
            printf("Encerrando.\n");
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 5);

    vd_libera(vd);
    return 0;
}
