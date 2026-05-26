#ifndef ALUNO_H
#define ALUNO_H

#define MAX_ALUNOS 100

typedef struct {
    char  nome[50];
    float nota1;
    float nota2;
    float nota3;
    float media;
} Aluno;

extern Aluno alunos[MAX_ALUNOS];
extern int   totalAlunos;

float calcularMedia(float n1, float n2, float n3);
char* verificarSituacao(float media);
void  cadastrarAluno();
void  listarAlunos();
void  buscarAluno();
void  alterarNota();
void  exibirRelatorio();
void  salvarDados();
void  carregarDados();

#endif