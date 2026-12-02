//O que é a função "strcmp"?
//A função strcmp, que faz parte da biblioteca padrão <string.h> da linguagem C, é usada para comparar 
//duas strings lexicograficamente. Em termos simples, ela verifica se as strings são iguais ou determina 
//qual delas viria primeiro em um dicionário. O nome strcmp é uma abreviação para "string compare" (comparar string).

//O que faz essa função?
//A função strcmp compara os caracteres de duas strings, um por um, usando os seus valores na tabela ASCII. 
//A comparação para quando um dos seguintes eventos acontece:
//1.Os caracteres em uma determinada posição são diferentes.
//2.O final de uma das strings (o caractere nulo \0) é alcançado.

//O valor de retorno da função depende do resultado da comparação:
//1. 0: As duas strings são iguais.
//2. > 0 (um valor positivo): A string str1 é maior que a string str2. Isso significa que o 
//primeiro caractere diferente em str1 tem um valor ASCII maior que o caractere correspondente em str2.
//3. < 0 (um valor negativo): A string str1 é menor que a string str2. Isso significa que o primeiro 
//caractere diferente em str1 tem um valor ASCII menor que o caractere correspondente em str2.

//A sua sintaxe é:
//int strcmp(char *str1, char *str2);

//Compara str1 com str2.

#include <stdio.h>
#include <string.h>

int main() {
    char str1[] = "apple";
    char str2[] = "banana";
    char str3[] = "apple";

    int resultado1, resultado2, resultado3;

    // Comparação 1: 'apple' vs 'banana'
    resultado1 = strcmp(str1, str2); 

    // Comparação 2: 'apple' vs 'apple'
    resultado2 = strcmp(str1, str3);

    // Comparação 3: 'banana' vs 'apple'
    resultado3 = strcmp(str2, str1); 

    printf("strcmp('apple', 'banana') = %d\n", resultado1); // Saída: < 0 (valor negativo)
    printf("strcmp('apple', 'apple') = %d\n", resultado2);   // Saída: 0
    printf("strcmp('banana', 'apple') = %d\n", resultado3); // Saída: > 0 (valor positivo)

    // Usando a comparação para lógica
    if (strcmp(str1, str3) == 0) {
        printf("\nAs strings 'apple' e 'apple' sao iguais.\n");
    }

    if (strcmp(str1, str2) < 0) {
        printf("'apple' vem antes de 'banana' em ordem alfabetica.\n");
    }

    return 0;
}