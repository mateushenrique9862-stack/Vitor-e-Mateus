#include<stdio.h>
#include "produto.h"
#include "utils.h"

void editarProduto()
{
    FILE *f = fopen(ARQUIVO_PRODUTOS, "r+b");
    Produto p;
    int id, n = 0;

    if (f == NULL)
    {
        printf("Nenhum produto cadastrado.\n\n");
        return;
    }

    id = lerInteiro("Produto a ser editado: \n");

    while(fread(&p, sizeof(Produto), 1, f) == 1)
    {
        if(p.id == id)
        {
            n = 1;
            break;
        }
    }

    if(!n)
    {
        printf("Produto nao encontrado.\n\n");
        fclose(f);
        return;
    }

    printf("\nDados atuais:\n");
    printf("Nome: %s\n", p.nome);
    printf("Categoria: %s\n", p.categoria);
    printf("Preco: %.2f\n", p.preco);
    printf("Estoque: %d\n\n", p.estoque);

    lerTexto("Novo nome: ", p.nome, sizeof(p.nome));
    lerTexto("Nova categoria: ", p.categoria, sizeof(p.categoria));
    p.preco = lerFloat("Novo preco: ");
    while (p.preco <= 0)
    {
        printf("Preco invalido. Deve ser maior que zero.\n");
        p.preco = lerFloat("Novo preco: ");
    }

    p.estoque = lerInteiro("Novo estoque: ");
    while (p.estoque < 0)
    {
        printf("Estoque invalido. Nao pode ser negativo.\n");
        p.estoque = lerInteiro("Novo estoque: ");
    }

    fseek(f, -(long)sizeof(Produto), SEEK_CUR);
    fwrite(&p, sizeof(Produto), 1, f);
    fclose(f);

    printf("Produto atualizado\n");
}
