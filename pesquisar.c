#include <stdio.h>
#include <ctype.h>
#include "produto.h"
#include "utils.h"

void pesquisarProduto(void);

/* Retorna 1 se "busca" aparecer dentro de "texto",
   ignorando diferencas entre letras maiusculas e minusculas. */
static int contemTexto(const char *texto, const char *busca) {
    int i, j;

    for (i = 0; texto[i] != '\0'; i++) {
        j = 0;

        while (busca[j] != '\0' &&
               texto[i + j] != '\0' &&
               tolower((unsigned char)texto[i + j]) ==
               tolower((unsigned char)busca[j])) {
            j++;
        }

        if (busca[j] == '\0') {
            return 1;
        }
    }

    return 0;
}

void pesquisarProduto(void) {
    FILE *f = fopen(ARQUIVO_PRODUTOS, "rb");
    Produto p;
    int opcao;
    int id;
    int encontrou = 0;
    char nome[50];

    if (f == NULL) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    do {
        printf("\nPesquisar por:\n");
        printf("1. ID\n");
        printf("2. Nome\n");
        opcao = lerInteiro("Escolha: ");

        if (opcao != 1 && opcao != 2) {
            printf("Opcao invalida.\n");
        }
    } while (opcao != 1 && opcao != 2);

    if (opcao == 1) {
        id = lerInteiro("Digite o ID do produto: ");
    } else {
        lerTexto("Digite o nome (ou parte dele): ", nome, sizeof(nome));
    }

    while (fread(&p, sizeof(Produto), 1, f) == 1) {
        if ((opcao == 1 && p.id == id) ||
            (opcao == 2 && contemTexto(p.nome, nome))) {

            printf("\n--- Produto encontrado ---\n");
            printf("ID: %d\n", p.id);
            printf("Nome: %s\n", p.nome);
            printf("Categoria: %s\n", p.categoria);
            printf("Estoque: %d\n", p.estoque);
            printf("Preco: R$ %.2f\n", p.preco);

            encontrou = 1;

            /* Para pesquisa por ID, basta encontrar um registro.
               Para nome, continuamos para mostrar todas as correspondencias. */
            if (opcao == 1) {
                break;
            }
        }
    }

    if (ferror(f)) {
        printf("Erro ao ler o arquivo de produtos.\n");
    } else if (!encontrou) {
        printf("Produto nao encontrado.\n");
    }

    fclose(f);
}

