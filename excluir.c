#include <stdio.h>
#include "produto.h"
#include "utils.h"

void excluirProduto(void) {
    FILE *f;
    FILE *temp;
    FILE *backupCheck;
    Produto p;
    int id;
    int encontrou = 0;
    int erro = 0;

    f = fopen(ARQUIVO_PRODUTOS, "rb");

    if (f == NULL) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    /* Evita sobrescrever um backup deixado por uma execucao anterior. */
    backupCheck = fopen("produtos.bak", "rb");
    if (backupCheck != NULL) {
        fclose(backupCheck);
        fclose(f);
        printf("Existe um arquivo produtos.bak. Verifique-o antes de excluir outro produto.\n");
        return;
    }

    id = lerInteiro("Digite o ID do produto que deseja excluir: ");

    temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(f);
        return;
    }

    /* Copia para temp.dat todos os produtos, exceto o de ID escolhido. */
    while (fread(&p, sizeof(Produto), 1, f) == 1) {
        if (p.id == id) {
            encontrou = 1;
        } else if (fwrite(&p, sizeof(Produto), 1, temp) != 1) {
            erro = 1;
            break;
        }
    }

    if (ferror(f)) {
        erro = 1;
    }

    if (fclose(f) != 0) {
        erro = 1;
    }

    if (fclose(temp) != 0) {
        erro = 1;
    }

    if (erro) {
        remove("temp.dat");
        printf("Erro ao processar os arquivos. O arquivo original foi mantido.\n");
        return;
    }

    if (!encontrou) {
        remove("temp.dat");
        printf("Produto nao encontrado.\n");
        return;
    }

    /* Primeiro preserva o original como backup. */
    if (rename(ARQUIVO_PRODUTOS, "produtos.bak") != 0) {
        remove("temp.dat");
        printf("Nao foi possivel preparar a substituicao. O arquivo original foi mantido.\n");
        return;
    }

    /* Depois coloca o arquivo temporario no lugar do original. */
    if (rename("temp.dat", ARQUIVO_PRODUTOS) != 0) {
        if (rename("produtos.bak", ARQUIVO_PRODUTOS) != 0) {
            printf("ERRO: nao foi possivel restaurar o arquivo original. Nao apague produtos.bak.\n");
        } else {
            printf("Nao foi possivel concluir a exclusao. O arquivo original foi restaurado.\n");
            remove("temp.dat");
        }
        return;
    }

    if (remove("produtos.bak") != 0) {
        printf("Produto excluido, mas nao foi possivel remover o backup produtos.bak.\n");
    } else {
        printf("Produto excluido com sucesso.\n");
    }
}
