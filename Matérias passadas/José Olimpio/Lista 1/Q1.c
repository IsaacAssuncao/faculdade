#include <stdio.h>
#include <stdlib.h>

int main() {

    int flag;
    
    printf("Digite 1 se quiser que o programa execute, se nao, digite 0 para encerrar: ");

    scanf("%d", &flag);

    while (flag) {

        int tamanhoA, tamanhoB;
        float *ptrA = NULL;
        float *ptrB = NULL;
        float *ptrC = NULL;
        float somaB = 0;

        printf("Digite o tamanho do vetor de A: ");

        scanf("%d", &tamanhoA);

        printf("Digite o tamanho do vetor de B: ");

        scanf("%d", &tamanhoB);

        if(tamanhoA <= 0 || tamanhoB <= 0)
        {
            printf("Erro, digite valores positivos maiores que 0.\n");
            continue;
        }

        // Aloca e verifica o vetor A
        ptrA = (float*)calloc(tamanhoA, sizeof(float));

        if (ptrA == NULL) {

            printf("Erro: falha na alocacao de memoria para o vetor A.\n");

            continue; // Reinicia o loop
        }

        // Aloca e verifica o vetor B
        ptrB = (float*)calloc(tamanhoB, sizeof(float));

        if (tamanhoB == NULL) {

            printf("Erro: falha na alocacao de memoria para o vetor B.\n");

            free(ptrA); // Libera o vetor A antes de continuar
            continue;
        }
        
        // Aloca e verifica o vetor C
        ptrC = (float*)calloc(tamanhoA, sizeof(float));

        if (ptrC == NULL) {

            printf("Erro: falha na alocacao de memoria para o vetor C.\n");

            free(ptrA); // Libera o vetor A

            free(ptrB); // Libera o vetor B
            continue;
        }

        // Entrada dos valores do vetor A
        for (int i = 0; i < tamanhoA; i++) {

            printf("Agora digite o valor de A[%d]: ", i);

            scanf("%f", &ptrA[i]);
        }
        
        // Entrada dos valores do vetor B e soma
        for (int i = 0; i < tamanhoB; i++) {

            printf("Agora digite o valor de B[%d]: ", i);

            scanf("%f", &ptrB[i]);

            somaB += ptrB[i];
        }

        // Cálculo e impressão do vetor C
        printf("\nOs valores do vetor C sao:\n");

        for (int i = 0; i < tamanhoA; i++) {

            ptrC[i] = ptrA[i] * somaB;

            printf("pC[%d] = %.2f\n", i, ptrC[i]);
        }
        
        // Liberação de memória ao final da execução bem-sucedida
        free(ptrA);
        free(ptrB);
        free(ptrC);

        printf("\nDigite 1 se quiser que o programa execute, se nao, digite 0 para encerrar: ");

        scanf("%d", &flag);
    }
    
    return 0;
}