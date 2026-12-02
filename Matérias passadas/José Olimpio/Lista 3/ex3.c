#include <stdio.h>
#include <stdbool.h>

#define TAMANHO 3
#define VAZIO '+'
#define JOGADOR1 'X'
#define JOGADOR2 'O'

// Variáveis globais para o tabuleiro (matriz 3x3)
char tabuleiro[TAMANHO][TAMANHO];

// Função 1: Inicializa o tabuleiro com o caractere VAZIO ('+')
void inicializar_tabuleiro() {
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            tabuleiro[i][j] = VAZIO;
        }
    }
}

// Função 2: Mostra o conteúdo atual do tabuleiro 3x3
void mostrar_tabuleiro() {
    printf("\n--- Jogo-da-Velha ---\n");
    printf("  0 1 2\n");
    for (int i = 0; i < TAMANHO; i++) {
        printf("%d ", i);
        for (int j = 0; j < TAMANHO; j++) {
            printf("%c ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

 /* Função 3: Realiza a jogada de um jogador.
 * * para linha: Posição da linha (0, 1 ou 2)
 * para coluna: Posição da coluna (0, 1 ou 2)
 * para marcador: Caractere do jogador ('X' ou 'O')
 * return true se a jogada foi bem sucedida (posição válida e vazia), false caso contrário.
 */
bool realizar_jogada(int linha, int coluna, char marcador) {
    // 1. Verificar se as coordenadas são válidas
    if (linha < 0 || linha >= TAMANHO || coluna < 0 || coluna >= TAMANHO) {
        printf("ERRO: Posicao (%d, %d) fora dos limites do tabuleiro.\n", linha, coluna);
        return false;
    }

    // 2. Verificar se a célula está vazia ('+')
    // A jogada é bem sucedida apenas se a célula for VAZIO ('+').
    // Se a célula já contiver 'X' ou 'O', a jogada é mal sucedida.
    if (tabuleiro[linha][coluna] == VAZIO) {
        tabuleiro[linha][coluna] = marcador;
        return true;
    } else {
        printf("ERRO: Posicao (%d, %d) ja esta ocupada por '%c'.\n", linha, coluna, tabuleiro[linha][coluna]);
        return false;
    }
}

/**
 * Função 4: Verifica se o jogador atual venceu a partida.
 * * para marcador: Caractere do jogador a ser verificado ('X' ou 'O')
 * return true se o jogador venceu, false caso contrário.
 */
bool verificar_vitoria(char marcador) {
    // 1. Verificar linhas
    for (int i = 0; i < TAMANHO; i++) {
        if (tabuleiro[i][0] == marcador && tabuleiro[i][1] == marcador && tabuleiro[i][2] == marcador) {
            return true;
        }
    }

    // 2. Verificar colunas
    for (int j = 0; j < TAMANHO; j++) {
        if (tabuleiro[0][j] == marcador && tabuleiro[1][j] == marcador && tabuleiro[2][j] == marcador) {
            return true;
        }
    }

    // 3. Verificar diagonal principal
    if (tabuleiro[0][0] == marcador && tabuleiro[1][1] == marcador && tabuleiro[2][2] == marcador) {
        return true;
    }

    // 4. Verificar diagonal secundária
    if (tabuleiro[0][2] == marcador && tabuleiro[1][1] == marcador && tabuleiro[2][0] == marcador) {
        return true;
    }

    return false;
}

// Função 5: Verifica se o jogo resultou em empate (tabuleiro cheio sem vencedor)
bool verificar_empate() {
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            if (tabuleiro[i][j] == VAZIO) {
                return false; // Ainda há espaços vazios
            }
        }
    }
    return true; // Não há espaços vazios e ninguém venceu (verificado no main)
}

// Função principal do jogo
int main() {
    int linha, coluna;
    int jogador_atual = 1; // 1 para Jogador1 ('X'), 2 para Jogador2 ('O')
    char marcador_atual;
    bool jogo_em_andamento = true;

    inicializar_tabuleiro();
    
    printf("Jogador 1: '%c' | Jogador 2: '%c'\n", JOGADOR1, JOGADOR2);

    while (jogo_em_andamento) {
        mostrar_tabuleiro();

        // Determina o jogador e marcador da rodada
        if (jogador_atual == 1) {
            marcador_atual = JOGADOR1;
            printf("Jogador 1 (%c), digite a linha e coluna (ex: 0 1): ", marcador_atual);
        } else {
            marcador_atual = JOGADOR2;
            printf("Jogador 2 (%c), digite a linha e coluna (ex: 2 0): ", marcador_atual);
        }
        
        // Lê a entrada do usuário
        if (scanf("%d %d", &linha, &coluna) != 2) {
            printf("Entrada invalida. Digite dois numeros (linha e coluna).\n");
            // Limpa o buffer de entrada
            while (getchar() != '\n');
            continue; // Pula para a próxima iteração do loop
        }

        // Tenta realizar a jogada
        if (realizar_jogada(linha, coluna, marcador_atual)) {
            // Jogada bem sucedida
            
            // 1. Verificar vitória
            if (verificar_vitoria(marcador_atual)) {
                mostrar_tabuleiro();
                printf("O Jogador %d ('%c') VENCEU A PARTIDA!\n", jogador_atual, marcador_atual);
                jogo_em_andamento = false;
            } 
            // 2. Verificar empate (apenas se não houver vitória)
            else if (verificar_empate()) {
                mostrar_tabuleiro();
                printf("A PARTIDA TERMINOU EM EMPATE! O tabuleiro esta cheio.\n");
                jogo_em_andamento = false;
            } 
            // 3. Trocar de jogador se o jogo continua
            else {
                jogador_atual = (jogador_atual == 1) ? 2 : 1;
            }
        }
        // Se a jogada foi mal sucedida, o loop continua e o mesmo jogador joga novamente.
    }

    return 0;
}