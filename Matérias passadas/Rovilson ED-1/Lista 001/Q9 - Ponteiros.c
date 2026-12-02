#include <stdio.h>
#include <stdlib.h>

int main()
{
    int N;
    printf("Digite o tamanho do vetor: ");
    scanf("%d", &N);
    
    int *v = malloc(N * sizeof(int));
    
    for(int i = 0; i < N; i++)
    {
        v[i] = i * i;
        printf("O quadrado dos indices do vetor v na posicao [%d] e: %d\n",i, v[i]);
    }
    free(v);
    return 0;
}