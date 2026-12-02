#include <stdio.h>
#include <stdlib.h>

int main() {

    int flag;

    printf("Digite 1 se quiser que o programa seja executado, e 0 se deseja encerrar: ");

    scanf("%d", &flag);

    while (flag) {

        int tamanhoA, tamanhoB;

        float *ptrA = NULL, *ptrB = NULL, *ptrC = NULL;

        printf("Digite o tamanho do vetor A: ");

        scanf("%d", &tamanhoA);
        
        printf("Agora digite o tamanho do vetor B: ");

        scanf("%d", &tamanhoB);

        if (tamanhoA != tamanhoB) {

            printf("Erro: O vetor A e o vetor B devem ter o mesmo tamanho. Por favor, tente novamente.\n");

            continue; // Volta para o inicio do loop do while
        }
    
        if(tamanhoA <= 0 || tamanhoB <= 0)
        {
            printf("Erro, digite valores positivos maiores que 0.\n");
            continue;
        }

        // Alocação de memória e verificação de erro 

        ptrA = (float*)calloc(tamanhoA, sizeof(float));

        if (ptrA == NULL) {

            printf("Erro: Falha na alocacao de memoria para o vetor A.\n");

            // Não há necessidade de 'free' aqui, pois nada foi alocado com sucesso.

            continue; // Reinicia o loop para a próxima tentativa.
        }

        ptrB = (float*)calloc(tamanhoB, sizeof(float));

        if (ptrB == NULL) {

            printf("Erro: Falha na alocacao de memoria para o vetor B.\n");

            free(ptrA); // Libera o que foi alocado.

            continue;   // Reinicia o loop.
        }

        ptrC = (float*)calloc(tamanhoA, sizeof(float));

        if (ptrC == NULL) {

            printf("Erro: Falha na alocacao de memoria para o vetor C.\n");

            free(ptrA);

            free(ptrB);

            continue;
        }
        
        //Entrada de dados para os vetores A e B
        printf("Digite o(s) valore(s) do vetor A.\n");

        for (int i = 0; i < tamanhoA; i++) {

            printf("A[%d] = ", i);

            scanf("%f", &ptrA[i]);
        }
        
        printf("Digite o(s) valore(s) do vetor B.\n");

        for (int i = 0; i < tamanhoB; i++) {

            printf("B[%d] = ", i);

            scanf("%f", &ptrB[i]);
        }

        // Soma dos vetores
        for (int i = 0; i < tamanhoA; i++) {

            ptrC[i] = ptrA[i] + ptrB[i];
        }

        // Impressão dos resultados
        printf("O(s) valore(s) do vetor C e(sao):\n");

        for (int i = 0; i < tamanhoA; i++) {

            printf("C[%d] = %.2f\n", i, ptrC[i]);
        }

        // Liberação de memória após a execução bem-sucedida
        free(ptrA);
        free(ptrB);
        free(ptrC);

        printf("\nDigite 1 se quiser que o programa seja executado, e 0 se deseja encerrar: ");
        scanf("%d", &flag);
    }

    return 0;
}