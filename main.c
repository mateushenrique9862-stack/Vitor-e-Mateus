#include<stdio.h>
#include<string.h>
#include "utils.h"
#include "produto.h"

void excluirProduto(){
    printf("Digite o id do produto que deseja excluir: ");
}
void pesquisarProduto(){
    printf("Digite o id do produto que deseja pesquisar: ");
}
void resumoProdutos(){
    printf("Resumo dos produtos: \n");
}



int main(void){
    int opcao;

    printf("-------------------------------------------\n\n");
    printf("=========Lojinha vm==========\n");
    printf("======Jogos eletronicos======\n");
    printf("--------------------------------------------\n\n");

    do{

    printf("Escolha uma opcao\n");
    printf("1.Comprar\n");
    printf("2.Inserir produto\n");
    printf("3.Listar produtos\n");
    printf("4.Editar produto\n");
    printf("5.Excluir produto\n");
    printf("6.Pesquisar produto\n");
    printf("7.Resumo dos produtos\n");
    printf("8.Sair da loja\n");
    opcao = lerInteiro ("Escolha: ");

switch (opcao) {
    case 1:
        comprar();break;
    case 2:
        inserirProduto();break;
    case 3:
        listarProdutos();break;
    case 4:
        editarProduto();break;
    case 5:
        excluirProduto();break;
    case 6:
        pesquisarProduto();break;
    case 7:
        resumoProdutos();break;
    case 8:
        printf("Saindo da loja...\n");break;
    default:
        printf("Opcao invalida!\n");break;
}
    }while (opcao != 8);

    return 0;

}
