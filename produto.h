#ifndef PRODUTO_H
#define PRODUTO_H

#define ARQUIVO_PRODUTOS "produtos.dat"

typedef struct {
    int id;
    char nome[50];
    char categoria[30];
    int estoque;
    float preco;
} Produto;

void inserirProduto();
void listarProdutos();
void editarProduto();
void excluirProduto();
void pesquisarProduto();
void resumoProdutos();
void comprar();

#endif
