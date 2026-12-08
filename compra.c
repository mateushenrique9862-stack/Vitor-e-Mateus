#include<stdio.h>
#include "produto.h"
#include "utils.h"

void comprar(){
    FILE *f = fopen(ARQUIVO_PRODUTOS, "r+b");
    Produto p;
    int id, qtd, n = 0;

    if (f == NULL) {
        printf("Nenhum produto.\n");
        return;
    }

    id = lerInteiro("Codigo do produto: ");

    while (fread(&p, sizeof(Produto), 1, f) == 1) {
        if (p.id == id) {
            n = 1;
            break;
        }
    }

    if (!n) {
        printf("Produto nao encontrado.\n");
        fclose(f);
        return;
    }

    printf("%s - R$ %.2f - %d em estoque\n", p.nome, p.preco, p.estoque);

    qtd = lerInteiro("Quantidade: ");
    while (qtd <= 0 || qtd > p.estoque) {
        printf("Quantidade invalida (maximo %d).\n", p.estoque);
        qtd = lerInteiro("Quantidade: ");
    }

    if (!qtd) {
        printf("Produto acabou.\n");
        fclose(f);
        return;
    }

    p.estoque = p.estoque - qtd;

    fseek(f, -(long)sizeof(Produto), SEEK_CUR);
    fwrite(&p, sizeof(Produto), 1, f);
    fclose(f);

    printf("Compra realizada, total: R$ %.2f\n", p.preco * qtd);
}
