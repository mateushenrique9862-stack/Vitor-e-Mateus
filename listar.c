#include <stdio.h>
#include "produto.h"

void listarProdutos(void) {
    FILE *f = fopen(ARQUIVO_PRODUTOS, "rb");
    Produto p;
    int total = 0;

    if (f == NULL) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    printf("\n%-6s %-20s %-15s %8s %10s\n", "id", "nome", "categoria", "estoque", "preco");
    printf("-----------------------------------------------------------------\n");

    while (fread(&p, sizeof(Produto), 1, f) == 1) {
        printf("%-6d %-20s %-15s %8d %10.2f\n", p.id, p.nome, p.categoria, p.estoque, p.preco);
        total++;
    }
    fclose(f);

    if (total == 0) {
        printf("(nenhum produto cadastrado)\n");
    } else {
        printf("\nTotal: %d produto(s)\n\n", total);
    }
}
