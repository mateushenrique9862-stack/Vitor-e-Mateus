#include<stdio.h>
#include "produto.h"
#include "utils.h"

int idExiste(int id) {
    FILE *f = fopen(ARQUIVO_PRODUTOS, "rb");
    Produto p;

    if (f == NULL) {
        return 0;
    }

    while (fread(&p, sizeof(Produto), 1, f) == 1) {
        if (p.id == id) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

void inserirProduto() {
    Produto p;

    printf("\n--- Cadastrar produto ---\n");

    p.id = lerInteiro("ID: ");
    while (p.id <= 0 || idExiste(p.id)) {
        if (p.id <= 0) {
            printf("O ID deve ser maior que zero.\n");
    } else {
        printf("Ja existe um produto com esse ID.\n");
    }
    p.id = lerInteiro("ID: ");
}

    lerTexto("Nome: ", p.nome, sizeof(p.nome));
    lerTexto("Categoria: ", p.categoria, sizeof(p.categoria));
    p.preco = lerFloat("Preco: ");

    while (p.preco <= 0) {

            printf("Preco invalido. Deve ser maior que zero.\n");
            p.preco = lerFloat("Preco: ");
    }

    p.estoque = lerInteiro("Estoque: ");
    while (p.estoque < 0) {
        printf("Estoque invalido. Nao pode ser negativo.\n");
        p.estoque = lerInteiro("Estoque: ");
    }

    FILE *f = fopen(ARQUIVO_PRODUTOS, "ab");
    if (f == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    fwrite(&p, sizeof(Produto), 1, f);
    fclose(f);

    printf("Produto cadastrado.\n\n");
}
