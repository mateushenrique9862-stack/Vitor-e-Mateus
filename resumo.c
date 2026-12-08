#include <stdio.h>
#include "produto.h"

void resumoProdutos(void) {
    FILE *f = fopen(ARQUIVO_PRODUTOS, "rb");
    Produto p;
    Produto maisCaro, maisBarato;

    int totalProdutos = 0;
    int totalEstoque = 0;
    float somaPrecos = 0.0f;
    float valorTotalEstoque = 0.0f;
    float precoMedio;

    if (f == NULL) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    while (fread(&p, sizeof(Produto), 1, f) == 1) {
        if (totalProdutos == 0) {
            maisCaro = p;
            maisBarato = p;
        }

        totalProdutos++;
        totalEstoque += p.estoque;
        somaPrecos += p.preco;
        valorTotalEstoque += p.preco * p.estoque;

        if (p.preco > maisCaro.preco) {
            maisCaro = p;
        }

        if (p.preco < maisBarato.preco) {
            maisBarato = p;
        }
    }

    if (ferror(f)) {
        printf("Erro ao ler o arquivo de produtos.\n");
        fclose(f);
        return;
    }

    fclose(f);

    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    precoMedio = somaPrecos / totalProdutos;

    printf("\n--- RESUMO DOS PRODUTOS ---\n");
    printf("Total de produtos cadastrados: %d\n", totalProdutos);
    printf("Preco medio dos produtos: R$ %.2f\n", precoMedio);
    printf("Produto mais caro: %s - R$ %.2f\n",
           maisCaro.nome, maisCaro.preco);
    printf("Produto mais barato: %s - R$ %.2f\n",
           maisBarato.nome, maisBarato.preco);
    printf("Unidades totais em estoque: %d\n", totalEstoque);
    printf("Valor total do estoque: R$ %.2f\n", valorTotalEstoque);
}
