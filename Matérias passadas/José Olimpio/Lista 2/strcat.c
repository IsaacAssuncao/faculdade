//O que é a função "strcat"?
//A função strcat, que faz parte da biblioteca padrão <string.h> da linguagem C, é usada para 
//concatenar (juntar) duas strings. O seu nome é uma abreviação para "string concatenate".

//O que essa função faz?
//A função strcat anexa uma string de origem ao final de uma string de destino. Ela encontra o 
//caractere nulo de terminação (\0) da string de destino e começa a copiar a string de origem a 
//partir desse ponto, substituindo o \0. Depois de copiar todos os caracteres da string de origem, 
//ela adiciona um novo \0 no final da string resultante.

//A sua sintaxe é:
//char *strcat(char *destino, char *origem);

//char *destino: É o ponteiro para a string que será modificada (a string de destino). É crucial que esta 
//string tenha espaço suficiente para armazenar a string de origem mais o seu próprio conteúdo original.

//char *origem: É o ponteiro para a string que será anexada ao final da string de destino.

#include <stdio.h>
#include <string.h>

int main() {
    char str1[50] = "Ola, ";
    char str2[] = "mundo!";

    // A string 'str1' tem 5 caracteres + o '\0'
    // A string 'str2' tem 6 caracteres + o '\0'
    // O array 'str1' tem um tamanho total de 50 posicoes, o que e suficiente
    strcat(str1, str2);

    printf("String concatenada: %s\n", str1); 
    // Saída: String concatenada: Ola, mundo!
    
    return 0;
}