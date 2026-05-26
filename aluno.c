#include <stdio.h>
#include <string.h>
#include "aluno.h"

Aluno alunos[MAX_ALUNOS];
int   totalAlunos = 0;

float calcularMedia(float n1, float n2, float n3) {
    return (n1 + n2 + n3) / 3.0;
}

char* verificarSituacao(float media) {
    return (media >= 6.0) ? "Aprovado" : "Reprovado";
}

void cadastrarAluno() {
    if (totalAlunos >= MAX_ALUNOS) {
        printf("Limite atingido!\n");
        return;
    }
    Aluno a;
    printf("\nNome: ");
    scanf(" %[^\n]", a.nome);
    printf("Nota 1: "); scanf("%f", &a.nota1);
    printf("Nota 2: "); scanf("%f", &a.nota2);
    printf("Nota 3: "); scanf("%f", &a.nota3);
    a.media = calcularMedia(a.nota1, a.nota2, a.nota3);
    alunos[totalAlunos++] = a;
    printf("Cadastrado! Media: %.2f - %s\n",
           a.media, verificarSituacao(a.media));
}

void listarAlunos() {
    if (totalAlunos == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }
    printf("\n=== LISTA DE ALUNOS ===\n");
    for (int i = 0; i < totalAlunos; i++) {
        printf("\n[%d] %s\n", i+1, alunos[i].nome);
        printf("    Notas: %.1f | %.1f | %.1f\n",
               alunos[i].nota1, alunos[i].nota2, alunos[i].nota3);
        printf("    Media: %.2f | %s\n",
               alunos[i].media,
               verificarSituacao(alunos[i].media));
    }
    printf("\nTotal: %d aluno(s)\n", totalAlunos);
}

void buscarAluno() {
    if (totalAlunos == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }
    char busca[50];
    printf("\nDigite o nome (ou parte do nome): ");
    scanf(" %[^\n]", busca);

    int encontrou = 0;
    printf("\n=== RESULTADO DA BUSCA ===\n");

    for (int i = 0; i < totalAlunos; i++) {
        if (strstr(alunos[i].nome, busca) != NULL) {
            printf("\n[%d] %s\n", i + 1, alunos[i].nome);
            printf("    Notas: %.1f | %.1f | %.1f\n",
                   alunos[i].nota1, alunos[i].nota2, alunos[i].nota3);
            printf("    Media: %.2f | %s\n",
                   alunos[i].media,
                   verificarSituacao(alunos[i].media));
            encontrou++;
        }
    }

    if (encontrou == 0) {
        printf("Nenhum aluno encontrado com esse nome.\n");
    } else {
        printf("\n%d aluno(s) encontrado(s).\n", encontrou);
    }
}

void alterarNota() {
    if (totalAlunos == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    printf("\n=== SELECIONE O ALUNO ===\n");
    for (int i = 0; i < totalAlunos; i++) {
        printf("[%d] %s\n", i + 1, alunos[i].nome);
    }

    int indice;
    printf("Numero do aluno: ");
    scanf("%d", &indice);

   
    if (indice < 1 || indice > totalAlunos) {
        printf("Aluno invalido!\n");
        return;
    }

    indice--; /* converte para índice do vetor (começa em 0) */

    printf("\nAluno: %s\n", alunos[indice].nome);
    printf("Notas atuais: %.1f | %.1f | %.1f\n",
           alunos[indice].nota1,
           alunos[indice].nota2,
           alunos[indice].nota3);

    int qual;
    printf("\nQual nota alterar? (1, 2 ou 3): ");
    scanf("%d", &qual);

    float nova;
    printf("Nova nota: ");
    scanf("%f", &nova);

    /* valida se a nota está entre 0 e 10 */
    if (nova < 0 || nova > 10) {
        printf("Nota invalida! Deve ser entre 0 e 10.\n");
        return;
    }

    switch (qual) {
        case 1: alunos[indice].nota1 = nova; break;
        case 2: alunos[indice].nota2 = nova; break;
        case 3: alunos[indice].nota3 = nova; break;
        default: printf("Nota invalida!\n"); return;
    }

    /* recalcula a média com a nota nova */
    alunos[indice].media = calcularMedia(
        alunos[indice].nota1,
        alunos[indice].nota2,
        alunos[indice].nota3
    );

    printf("\nNota alterada com sucesso!\n");
    printf("Nova media: %.2f | %s\n",
           alunos[indice].media,
           verificarSituacao(alunos[indice].media));
}

void exibirRelatorio() {
    if (totalAlunos == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    int aprovados   = 0;
    int reprovados  = 0;
    float somaMedias = 0;

    printf("|----------------------------------------------|\n");
    printf("|              RELATORIO FINAL                 |\n");
    printf("|----------------------------------------------|\n");

    /* percorre todos os alunos e classifica */
    for (int i = 0; i < totalAlunos; i++) {
        somaMedias += alunos[i].media;

        if (alunos[i].media >= 6.0) {
            aprovados++;
        } else {
            reprovados++;
        }
    }

    float mediaTurma = somaMedias / totalAlunos;

    printf("|  Total de alunos  : %-24d|\n", totalAlunos);
    printf("|  Aprovados        : %-24d|\n", aprovados);
    printf("|  Reprovados       : %-24d|\n", reprovados);
    printf("|  Media da turma   : %-24.2f|\n", mediaTurma);
    printf("|----------------------------------------------|\n");

    /* lista separada de aprovados */
    printf("|  APROVADOS:                                  |\n");
    for (int i = 0; i < totalAlunos; i++) {
        if (alunos[i].media >= 6.0) {
            printf("|  %-28s media: %.2f   |\n",
                   alunos[i].nome, alunos[i].media);
        }
    }

    printf("|----------------------------------------------|\n");

    /* lista separada de reprovados */
    printf("|  REPROVADOS:                                 |    \n");
    for (int i = 0; i < totalAlunos; i++) {
        if (alunos[i].media < 6.0) {
            printf("|  %-28s media: %.2f   |\n",
                   alunos[i].nome, alunos[i].media);
        }
    }

    printf("|----------------------------------------------|\n");
}

void salvarDados() {
    FILE *arq = fopen("alunos.dat", "wb");

    if (arq == NULL) {
        printf("Erro ao salvar os dados!\n");
        return;
    }

    /* salva o total de alunos primeiro */
    fwrite(&totalAlunos, sizeof(int), 1, arq);

    /* salva todos os alunos de uma vez */
    fwrite(alunos, sizeof(Aluno), totalAlunos, arq);

    fclose(arq);
    printf("Dados salvos com sucesso!\n");
}

void carregarDados() {
    FILE *arq = fopen("alunos.dat", "rb");


    if (arq == NULL) {
        return;
    }

    fread(&totalAlunos, sizeof(int), 1, arq);
    fread(alunos, sizeof(Aluno), totalAlunos, arq);

    fclose(arq);
    printf("%d aluno(s) carregado(s).\n", totalAlunos);
}