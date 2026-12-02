#include <stdio.h>

int main()
{
    int a = 10;
    int b = 20;
    int *ptra = &a;
    int *ptrb = &b;
    
    printf("O valor da variável a é: %d\n", a);
    printf("O valor davariável b é: %d\n", b);
    
    int aux = *ptra;
    a = *ptrb;
    b = aux;
    
    printf("O valor da variável a é: %d\n", a);
    printf("O valor davariável b é: %d\n", b);
    return 0;
}
