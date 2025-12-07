#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_ACERVO 20  // Constante para o tamanho máximo do acervo

// Definição da estrutura Livro
struct Livro {
    int codigo;
    char titulo[50];
    char autor[30];
    char area[30];
    int ano;
    char editora[30];
};

// Assinaturas (protótipos) das funções
void cadastrarLivros(struct Livro acervo[], int tamanho);
void imprimirLivros(struct Livro acervo[], int tamanho);
void pesquisarLivro(struct Livro acervo[], int tamanho, int codigoBusca);
void ordenarLivros(struct Livro acervo[], int tamanho);

int main() {
    struct Livro acervo[TAMANHO_ACERVO]; // Vetor de livros
    int opcao;
    int codigoBusca;
    int livrosCadastrados = 0; // Controle simples para saber se já cadastrou

    do {
        printf("\n===== SISTEMA DE GERENCIAMENTO DE LIVROS =====\n");
        printf("1 - Cadastrar livros\n");
        printf("2 - Imprimir todos os livros\n");
        printf("3 - Pesquisar livro por codigo\n");
        printf("4 - Ordenar livros por ano de publicacao\n");
        printf("5 - Sair do programa\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // limpa o ENTER deixado pelo scanf

        switch (opcao) {
            case 1:
                cadastrarLivros(acervo, TAMANHO_ACERVO);
                livrosCadastrados = 1;
                break;

            case 2:
                if (!livrosCadastrados) {
                    printf("\nNenhum livro cadastrado ainda.\n");
                } else {
                    imprimirLivros(acervo, TAMANHO_ACERVO);
                }
                break;

            case 3:
                if (!livrosCadastrados) {
                    printf("\nNenhum livro cadastrado para pesquisar.\n");
                } else {
                    printf("\nDigite o codigo do livro que deseja pesquisar: ");
                    scanf("%d", &codigoBusca);
                    getchar(); // limpa ENTER
                    pesquisarLivro(acervo, TAMANHO_ACERVO, codigoBusca);
                }
                break;

            case 4:
                if (!livrosCadastrados) {
                    printf("\nNenhum livro cadastrado para ordenar.\n");
                } else {
                    ordenarLivros(acervo, TAMANHO_ACERVO);
                    printf("\nLivros ordenados por ano de publicacao com sucesso!\n");
                }
                break;

            case 5:
                printf("\nSaindo do programa...\n");
                break;

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 5);

    return 0;
}

// ---------------------------------------------------------------
// Funcao para cadastrar todos os livros no vetor (20 livros)
// ---------------------------------------------------------------
void cadastrarLivros(struct Livro acervo[], int tamanho) {
    int i;

    printf("\n=== CADASTRO DE LIVROS (TOTAL: %d) ===\n", tamanho);

    for (i = 0; i < tamanho; i++) {
        printf("\n--- Cadastro do livro %d ---\n", i + 1);

        printf("Codigo: ");
        scanf("%d", &acervo[i].codigo);
        getchar();  // limpa ENTER

        printf("Titulo: ");
        fgets(acervo[i].titulo, 50, stdin);
        acervo[i].titulo[strcspn(acervo[i].titulo, "\n")] = '\0'; // remove \n

        printf("Autor: ");
        fgets(acervo[i].autor, 30, stdin);
        acervo[i].autor[strcspn(acervo[i].autor, "\n")] = '\0';

        printf("Area: ");
        fgets(acervo[i].area, 30, stdin);
        acervo[i].area[strcspn(acervo[i].area, "\n")] = '\0';

        printf("Ano de publicacao: ");
        scanf("%d", &acervo[i].ano);
        getchar();  // limpa ENTER

        printf("Editora: ");
        fgets(acervo[i].editora, 30, stdin);
        acervo[i].editora[strcspn(acervo[i].editora, "\n")] = '\0';

        printf("\nLivro %d cadastrado com sucesso!\n", i + 1);
    }
}

// ---------------------------------------------------------------
// Funcao para imprimir todos os livros do acervo
// ---------------------------------------------------------------
void imprimirLivros(struct Livro acervo[], int tamanho) {
    int i;

    printf("\n=== LISTA DE LIVROS DO ACERVO ===\n");

    for (i = 0; i < tamanho; i++) {
        printf("\nLivro %d\n", i + 1);
        printf("Codigo: %d\n", acervo[i].codigo);
        printf("Titulo: %s\n", acervo[i].titulo);
        printf("Autor: %s\n", acervo[i].autor);
        printf("Area: %s\n", acervo[i].area);
        printf("Ano: %d\n", acervo[i].ano);
        printf("Editora: %s\n", acervo[i].editora);
        printf("-----------------------------\n");
    }
}

// ---------------------------------------------------------------
// Funcao para pesquisar um livro pelo codigo
// ---------------------------------------------------------------
void pesquisarLivro(struct Livro acervo[], int tamanho, int codigoBusca) {
    int i = 0;
    int encontrado = 0; // flag para saber se achou

    while (i < tamanho && !encontrado) {
        if (acervo[i].codigo == codigoBusca) {
            printf("\nLivro encontrado!\n");
            printf("Codigo: %d\n", acervo[i].codigo);
            printf("Titulo: %s\n", acervo[i].titulo);
            printf("Autor: %s\n", acervo[i].autor);
            printf("Area: %s\n", acervo[i].area);
            printf("Ano: %d\n", acervo[i].ano);
            printf("Editora: %s\n", acervo[i].editora);
            encontrado = 1; // marca que encontrou
        } else {
            i++;
        }
    }

    if (!encontrado) {
        printf("\nLivro com codigo %d NAO encontrado no acervo.\n", codigoBusca);
    }
}

// ---------------------------------------------------------------
// Funcao para ordenar os livros por ano de publicacao (Bubble Sort)
// ---------------------------------------------------------------
void ordenarLivros(struct Livro acervo[], int tamanho) {
    int i, j;
    struct Livro temp; // variavel temporaria para troca

    // BubbleSort: dois lacos for aninhados
    for (i = 0; i < tamanho - 1; i++) {
        for (j = 0; j < tamanho - 1 - i; j++) {
            if (acervo[j].ano > acervo[j + 1].ano) {
                // Troca de posicao (swap)
                temp = acervo[j];
                acervo[j] = acervo[j + 1];
                acervo[j + 1] = temp;
            }
        }
    }
}
