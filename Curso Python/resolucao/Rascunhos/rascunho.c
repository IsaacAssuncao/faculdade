#include <stdio.h>

int main()
{
    int n[10], cont = 0, aux;

    for(int i = 0; i < 10; i++)
    {
        scanf("%d", &n[i]);
    }

    for(int i = 0; i < 9; i++)
    {
        cont++;
        
        for(int j = cont; j < 10; j++)
        {
            if(n[i] > n[j])
            {
                aux = n[i];
                n[i] = n[j];
                n[j] = aux;
            }
        }
    }

    for(int i = 0; i < 10; i++)
    {
        printf("%d ", n[i]);
    }
}