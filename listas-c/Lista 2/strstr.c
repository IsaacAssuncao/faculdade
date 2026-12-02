#include <stdio.h>
#include <string.h>

int main() {
    const char *frase = "Programar em C e fascinante!";
    const char *palavra1 = "C e";
    const char *palavra2 = "Python";

    char *resultado1 = strstr(frase, palavra1);
    char *resultado2 = strstr(frase, palavra2);

    // Verificando o primeiro resultado
    if (resultado1 != NULL) {
        printf("A substring \"%s\" foi encontrada.\n", palavra1);
        printf("A partir do caractere '%c', a string e: %s\n", *resultado1, resultado1);
    } else {
        printf("A substring \"%s\" nao foi encontrada.\n", palavra1);
    }

    printf("\n"); // Adiciona uma linha em branco para melhor visualização

    // Verificando o segundo resultado
    if (resultado2 != NULL) {
        printf("A substring \"%s\" foi encontrada.\n", palavra2);
    } else {
        printf("A substring \"%s\" nao foi encontrada.\n", palavra2);
    }

    return 0;
}