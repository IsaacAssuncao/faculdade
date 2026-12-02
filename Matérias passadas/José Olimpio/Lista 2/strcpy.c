//O que é a função "strcpy"?
//A função strcpy, que faz parte da biblioteca padrão <string.h> da linguagem C, é usada para copiar uma  
//string de uma área da memória para outra. O seu nome é uma abreviação de "string copy" (cópia de string).

//O que essa função faz?
//A função strcpy lê os caracteres da string de origem, um a um, e os copia para a string de destino até que o caractere 
//nulo de terminação (\0) seja encontrado. Ela copia o \0 também, garantindo que a nova string seja terminada corretamente.

//A sua sintaxe é:
//char *strcpy(char *destino, char *origem);

//char *destino: É o ponteiro para o array de caracteres onde a string copiada será armazenada. 
//Este array deve ter espaço suficiente para a string de origem, incluindo o \0.

//char *origem: É o ponteiro para o array de caracteres que contém a string a ser copiada.

#include <stdio.h>
#include <string.h>

int main() {
    char str_origem[] = "Hello World!";
    char str_destino[20]; // O array de destino deve ter tamanho suficiente

    // Copia a string de origem para a de destino
    strcpy(str_destino, str_origem);

    printf("String de origem: %s\n", str_origem);
    printf("String de destino: %s\n", str_destino);
    
    return 0;
}