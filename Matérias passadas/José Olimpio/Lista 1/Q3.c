#include <stdio.h>
#include <stdlib.h>

int main()
{
    int flag;

    printf("\nDeseja executar o programa? 1 =Sim, 0 = Nao): ");

    scanf("%d", &flag);

    while(flag)
    {
        int tamanhoA;
        int tamanhoB;
        int *conjuntoA = NULL;
        int *conjuntoB = NULL;

        printf("Digite o tamanho do vetor A: ");

        scanf("%d", &tamanhoA);
        
        printf("Agora digite o tamanho do vetor B: ");

        scanf("%d", &tamanhoB);

        // Verifica se o tamanho dos vetores sao positivos
        if(tamanhoA <= 0 || tamanhoB <= 0)
        {
            printf("Erro, digite valores positivos maiores que 0.\n");
            continue;
        }

        // Alocação de memória e verificação de erro 
        conjuntoA = (int*) calloc(tamanhoA, sizeof(int));

        if (conjuntoA == NULL) {

            printf("Erro: Falha na alocacao de memoria para o vetor A.\n");

            continue; // Reinicia o loop para a próxima tentativa.
        }

        conjuntoB = (int*) calloc(tamanhoB, sizeof(int));
        
        if (conjuntoB == NULL) {

            printf("Erro: Falha na alocacao de memoria para o vetor B.\n");

            free(conjuntoA); // Libera o que foi alocado.

            continue;   // Reinicia o loop.
        }
        
        printf("Digite o(s) valore(s) do vetor A.\n");

        for(int i = 0; i < tamanhoA; i++)
        {
            printf("A[%d] = ", i);

            scanf("%d", &conjuntoA[i]);
        }

        printf("Digite o(s) valore(s) do vetor B.\n");

        for (int i = 0; i < tamanhoB; i++) {

            printf("B[%d] = ", i);

            scanf("%d", &conjuntoB[i]);
        }

        int tamanhouniao = 0;
        int *uniao = NULL;

        uniao = (int*) calloc(tamanhoA + tamanhoB, sizeof(int));

        // Para armazenar o(s) valore(s) do conjunto A
        for(int i = 0; i < tamanhoA; i++)
        {
            uniao[tamanhouniao++] = conjuntoA[i];
        }

        // Verifica se algum valor de B esta em A, se nao, eh adicionado na uniao entre eles
        for(int i = 0; i < tamanhoB; i++)
        {
            int estapresente = 0;

            for(int j = 0; j < tamanhoA; j++)
            {
                if(conjuntoA[j] == conjuntoB[i])
                {
                    estapresente = 1;

                    break;
                }
            }
            if(estapresente == 0)
            {
                uniao[tamanhouniao++] = conjuntoB[i];
            }
        }

        // Redimensiona o array da união para o tamanho final
        uniao = (int*) realloc(uniao, tamanhouniao * sizeof(int));

        if (uniao == NULL && tamanhouniao > 0) 
        {
            printf("Erro ao redimensionar o array de uniao.\n");
        }

        int tamanhointerseccao = 0;

        int *interseccao = NULL;
    
        // Operacao simples para verificar qual o menor tamanho e aloca-lo para a operacao principal
        interseccao = (int*) calloc((tamanhoA < tamanhoB ? tamanhoA : tamanhoB), sizeof(int));

        // Se der erro de alocacao, liberar toda a memoria ja reservada anteriormente
        if(interseccao == NULL)
        {
            printf("Erro na alocacao de memoria para a interseccao.\n");
            free(conjuntoA);
            free(conjuntoB);
            free(uniao);
            continue;
        }
        //Operacao para achar a interseccao entre os dois conjuntos
        for(int i = 0; i < tamanhoA; i++)
        {
            for(int j = 0; j < tamanhoB; j++)
            {
                if(conjuntoA[i] == conjuntoB[j])
                {
                    // Verificar se o numero ja esta presente na interseccao

                    int estapresente = 0;

                    for(int k = 0; k < tamanhointerseccao; k++)
                    {
                        if(conjuntoA[i] == interseccao[k])
                        {
                            estapresente = 1;

                            break;
                        }
                    }
                    if(estapresente == 0)
                    {
                        interseccao[tamanhointerseccao++] = conjuntoA[i];
                    }
                    break;
                }
            }
        }
        // Redimensiona o array da interseção para o tamanho final
        interseccao = (int*)realloc(interseccao, tamanhointerseccao * sizeof(int));

        if (interseccao == NULL && tamanhointerseccao > 0) 
        {
            printf("Erro ao redimensionar o array de interseccao.\n");
        }
        
        printf("\nConjunto A: { ");

        for (int i = 0; i < tamanhoA; i++) 
        {
            if(i == tamanhoA - 1)
            {
                printf("%d}\n", conjuntoA[i]);
            }
            else{
                printf("%d,", conjuntoA[i]);
            }          
        }

        printf("Conjunto B: { ");

        for (int i = 0; i < tamanhoB; i++) 
        {
            if(i == tamanhoB - 1)
            {
                printf("%d}\n", conjuntoB[i]);
            }
            else{
                printf("%d,", conjuntoB[i]);
            }
        }
        
        printf("Uniao: { ");
        for (int i = 0; i < tamanhouniao; i++) 
        {
            if(i == tamanhouniao - 1)
            {
                printf("%d}\n", uniao[i]);
            }
            else{
                printf("%d,", uniao[i]);
            }
        }
        printf("Interseccao: { ");
        for (int i = 0; i < tamanhointerseccao; i++) {
            if(i == tamanhointerseccao - 1)
            {
                printf("%d}\n", interseccao[i]);
            }
            else{
                printf("%d,", interseccao[i]);
            }
        }

        // LIBERA A MEMÓRIA 
        free(conjuntoA);
        free(conjuntoB);
        free(uniao);
        free(interseccao);

        printf("\nDeseja executar o programa novamente? (1 = Sim, 0 = Nao): ");
        scanf("%d", &flag);
    }
    return 0;
}