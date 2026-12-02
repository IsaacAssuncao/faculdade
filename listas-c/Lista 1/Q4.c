#include <stdio.h>
#include <stdlib.h>

int main() {
    int num_mesas;
    int *lugares_disponiveis = NULL;
    int mesa_escolhida, lugares_desejados;
    int total_lugares_reservados = 0;
    int capacidade_total;

    // Fixa o número de mesas
    do {
        printf("Digite o numero de mesas (entre 50 e 200): ");
        scanf("%d", &num_mesas);
        if (num_mesas < 50 || num_mesas > 200) {
            printf("Numero invalido. Por favor, digite um valor entre 50 e 200.\n");
        }
    } while (num_mesas < 50 || num_mesas > 200);

    capacidade_total = num_mesas * 6;

    // Alocação dinâmica de memória
    lugares_disponiveis = (int *)calloc(num_mesas, sizeof(int));
    if (lugares_disponiveis == NULL) {
        printf("Erro ao alocar memoria. Encerrando o programa.\n");
        return 1;
    }

    // Inicializar o array com a capacidade de cada mesa
    for (int i = 0; i < num_mesas; i++) {
        lugares_disponiveis[i] = 6;
    }

    // Gerenciar reservas
    while (1) {

        printf("\nDigite o numero da mesa (1 a %d) ou 0 para sair: ", num_mesas);

        scanf("%d", &mesa_escolhida);

        // Condição de saída por digitação
        if (mesa_escolhida == 0) {
            break;
        }

        // Validação da mesa
        if (mesa_escolhida < 1 || mesa_escolhida > num_mesas) {

            printf("Mesa invalida. Tente novamente.\n");
            continue; // Pula para a próxima iteração
        }
        
        int indice_mesa = mesa_escolhida - 1;

        printf("Quantos lugares deseja reservar na mesa %d? ", mesa_escolhida);

        scanf("%d", &lugares_desejados);

        // Realiza a reserva
        if (lugares_desejados > 0 && lugares_desejados <= lugares_disponiveis[indice_mesa]) {

            lugares_disponiveis[indice_mesa] -= lugares_desejados;

            total_lugares_reservados += lugares_desejados;

            printf("Reserva realizada com sucesso!\n");

        } else {
            printf("Nao ha lugares suficientes na mesa pretendida. Lugares disponiveis.\n");
        }

        // Condição de saída por lotação
        if (total_lugares_reservados == capacidade_total) {
            printf("\nTodas as mesas estao completamente reservadas. Encerrando o programa.\n");
            break;
        }
    }

    // Liberar a memória alocada antes de encerrar
    free(lugares_disponiveis);

    return 0;
}
