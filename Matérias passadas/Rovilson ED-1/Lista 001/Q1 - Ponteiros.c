#include <stdio.h>

int main()
{
    int variavel = 42;
    int *p = &variavel;
    
    printf("O valor da variável é: %d\n", variavel);
    printf("O endereço da variável é: %p\n", &variavel);
    printf("O endereço armazenado no ponteiro é: %p\n", p);
    printf("O valor acessado via ponteiro é: %d\n", *p);
    return 0;
}
