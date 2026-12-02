#include <stdio.h>

void min_max(int *v, int n, int *menor, int *maior)
{
    *menor = v[0];
    *maior = v[0];

    for(int i = 1; i < n; i++)
    {
        if(v[i] < *menor)
        {
            *menor = v[i];
        }

        if(v[i] > *maior)
        {
            *maior = v[i];
        }
    }
}

int main()
{
    int vetor[] = {3, 17, 8, 1, 22, 5};
    int tamanho = 6;

    int menor, maior;

    min_max(vetor, tamanho, &menor, &maior);

    printf("Menor valor: %d\n", menor);
    printf("Maior valor: %d\n", maior);

    return 0;
}