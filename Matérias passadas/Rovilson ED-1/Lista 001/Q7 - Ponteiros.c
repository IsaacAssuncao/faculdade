#include <stdio.h>

void som_pro(int a, int b, int *soma, int *produto)
{
    *soma = a + b;
    *produto = a * b;
}

int main()
{
    int a = 5, b = 8;
    int soma, produto;

    som_pro(a, b, &soma, &produto);

    printf("Soma dos valores: %d\n", soma);
    printf("Produto dos valores: %d\n", produto);

    return 0;
}