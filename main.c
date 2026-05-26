#include <stdio.h>
#include "aluno.h"
#include "menu.h"

int main() {
    int opcao;

    
    carregarDados();

    do {
        exibirMenu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrarAluno();  salvarDados(); break;
            case 2: listarAlunos();                  break;
            case 3: buscarAluno();                   break;
            case 4: alterarNota();     salvarDados(); break;
            case 5: exibirRelatorio();               break;
            case 0: printf("Saindo...\n");           break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}