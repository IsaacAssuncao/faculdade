#include <stdio.h>

int main()
{
    int x = 7;
    
    int *p = &x;
    int **pp = &p;
    
    printf("O valor de x é:%d\n", **pp);
    
    **pp = 100;
    
    printf("O novo valor de x é: %d\n", x);
    return 0;
}
