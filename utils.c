#include <stdio.h>
#include <string.h>
#include "utils.h"

int lerInteiro(const char *mensagem) {
     char buffer[64];
    int valor;

    while (1) {
        printf("%s", mensagem);
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%d", &valor) == 1) {
            return valor;
        }
        printf("Entrada invalida. Digite um numero.\n");
    }
}

float lerFloat(const char *mensagem) {
    char buffer[64];
    float valor;

    while (1) {
        printf("%s", mensagem);
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%f", &valor) == 1) {
            return valor;
        }
        printf("Entrada invalida. Digite um numero.\n");
    }
}


    void lerTexto(const char *mensagem, char *destino, int tamanho) {
    while (1) {
        printf("%s", mensagem);
        fgets(destino, tamanho, stdin);
        destino[strcspn(destino, "\n")] = '\0';

        if (strlen(destino) > 0) {
            return;
        }
        printf("O campo nao pode ficar vazio.\n");
    }
}
