//O que é a função "srtlen"?
//A função strlen, que faz parte da biblioteca padrão <string.h> da linguagem C, é usada para determinar o 
//comprimento de uma string. O nome strlen é uma abreviação para "string length" (comprimento da string).

//O que essa função faz?
//A função strlen percorre uma string, caractere por caractere, até encontrar o caractere nulo de terminação (\0). Ela então retorna 
//o número de caracteres que foram lidos antes de encontrar o \0. O caractere \0 em si não é contado no comprimento total.

//A sua sixtase é:
//size_t strlen(char *str);

//size_t: Este é um tipo de dado unsigned integer (inteiro sem sinal) que é ideal para representar tamanhos de objetos e 
//contagens de caracteres. Ele é definido no arquivo de cabeçalho <stddef.h>, que é automaticamente incluído por <string.h>.

//char *str: É um ponteiro para a string que você quer medir.

#include <stdio.h>
#include <string.h>

int main() {
    char nome[] = "João Silva";
    int comprimento;

    // A função strlen percorre a string 'nome' até encontrar o '\0'
    // e retorna o número de caracteres contados.
    comprimento = strlen(nome);

    printf("A string eh: \"%s\"\n", nome);
    printf("O comprimento da string eh: %d\n", comprimento);

    return 0;
}
