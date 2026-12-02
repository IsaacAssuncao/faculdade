#include <stdio.h>

void incrementar(int *n)
{
    (*n)++;
}
int main()
{
    int variavel;
    printf("Digite um número: ");
    scanf("%d", &variavel);
    printf("O valor da variável é: %d\n", variavel);
    
    incrementar(&variavel);
    
    printf("O valor da variável incrementada e: %d\n", variavel);
    return 0;
}
