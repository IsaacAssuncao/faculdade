#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Função para simular o lançamento de dois dados
// Retorna a soma dos dados (2 a 12)
int rolar_dados() {
    // rand() % 6 + 1 gera um número de 1 a 6
    int dado1 = rand() % 6 + 1;
    int dado2 = rand() % 6 + 1;
    int soma = dado1 + dado2;
    printf("Dados: %d + %d = %d\n", dado1, dado2, soma);
    return soma;
}

// Função principal do jogo Craps
void jogar_craps() {
    int soma, ponto = 0;
    bool continuar_jogando = true;

    printf("\n--- Jogo de Craps ---\n");
    printf("Pressione ENTER para rolar os dados...\n");
    getchar(); // Espera pelo ENTER

    // Primeira jogada ("come-out roll")
    soma = rolar_dados();

    if (soma == 7 || soma == 11) {
        printf("Primeira jogada: VITORIA (Natural)!\n");
        continuar_jogando = false;
    } else if (soma == 2 || soma == 3 || soma == 12) {
        printf("Primeira jogada: DERROTA (Craps)!\n");
        continuar_jogando = false;
    } else {
        // A soma torna-se o ponto do jogador
        ponto = soma;
        printf("Ponto definido: %d. Voce precisa rolar %d novamente antes de rolar 7.\n", ponto, ponto);
    }

    // Fases seguintes (se o ponto foi estabelecido)
    while (continuar_jogando) {
        printf("Pressione ENTER para rolar novamente...\n");
        getchar(); // Espera pelo ENTER

        soma = rolar_dados();

        if (soma == ponto) {
            printf("VITORIA! Voce rolou o Ponto (%d) novamente.\n", ponto);
            continuar_jogando = false;
        } else if (soma == 7) {
            printf("DERROTA! Voce rolou 7 antes de rolar o Ponto (%d).\n", ponto);
            continuar_jogando = false;
        } else {
            printf("Continue jogando... (Nao foi %d nem 7)\n", ponto);
        }
    }
    printf("--- Fim do Jogo de Craps ---\n");
}