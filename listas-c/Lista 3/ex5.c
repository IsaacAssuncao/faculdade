#include <stdio.h>
#include <stdbool.h>

#define NUM_SORTEADAS 5
#define MAX_APOSTADAS 7
#define MAX_DEZENA 80

// Função para verificar se uma dezena está presente em um conjunto de dezenas
// Deve ser usada para verificar se uma dezena apostada está entre as sorteadas,
// ou para garantir que as dezenas de entrada são válidas e únicas.
bool contem_dezena(int dezena, const int dezenas[], int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        if (dezenas[i] == dezena) {
            return true;
        }
    }
    return false;
}

// Função para determinar a pontuação (acertos) de uma aposta.
// Recebe as 5 sorteadas e as dezenas apostadas (tamanho 5, 6 ou 7).
// Retorna a quantidade de acertos (0 a 5).
int pontuacao(const int sorteadas[], const int apostadas[], int num_apostadas) {
    int acertos = 0;
    for (int i = 0; i < num_apostadas; i++) {
        if (contem_dezena(apostadas[i], sorteadas, NUM_SORTEADAS)) {
            acertos++;
        }
    }
    return acertos;
}

// Função para ler as 5 dezenas sorteadas, garantindo que sejam únicas e válidas.
void ler_sorteadas(int sorteadas[]) {
    int i, dezena;
    printf("Digite as %d dezenas sorteadas (01 a %d):\n", NUM_SORTEADAS, MAX_DEZENA);
    for (i = 0; i < NUM_SORTEADAS; ) {
        printf("Dezena %d: ", i + 1);
        if (scanf("%d", &dezena) != 1 || dezena < 1 || dezena > MAX_DEZENA || contem_dezena(dezena, sorteadas, i)) {
            printf("Entrada invalida. Digite uma dezena valida (01 a %d) e unica.\n", MAX_DEZENA);
            // Limpa o buffer de entrada em caso de erro de leitura
            while (getchar() != '\n');
        } else {
            sorteadas[i] = dezena;
            i++;
        }
    }
}

// Função para ler uma aposta
bool ler_aposta(int *num_aposta, int *qtd_apostada, int dezenas_apostadas[]) {
    int i, dezena;
    printf("\n--- Nova Aposta ---\n");

    // Lê o número da aposta
    printf("Numero da Aposta: ");
    if (scanf("%d", num_aposta) != 1) {
        while (getchar() != '\n'); // Limpa buffer
        *num_aposta = 0; // Trata erro como fim
    }

    if (*num_aposta <= 0) {
        return false; // Fim da apuração
    }

    // Lê a quantidade de dezenas apostadas
    do {
        printf("Quantidade de dezenas apostadas (5, 6 ou 7): ");
        if (scanf("%d", qtd_apostada) != 1) {
             while (getchar() != '\n'); // Limpa buffer
             *qtd_apostada = 0; // Garante que o loop continua
        }
    } while (*qtd_apostada < 5 || *qtd_apostada > MAX_APOSTADAS);

    // Lê as dezenas apostadas
    printf("Digite as %d dezenas para a aposta %d:\n", *qtd_apostada, *num_aposta);
    for (i = 0; i < *qtd_apostada; ) {
        printf("Dezena %d: ", i + 1);
        if (scanf("%d", &dezena) != 1 || dezena < 1 || dezena > MAX_DEZENA || contem_dezena(dezena, dezenas_apostadas, i)) {
            printf("Entrada invalida. Digite uma dezena valida (01 a %d) e unica.\n", MAX_DEZENA);
            while (getchar() != '\n');
        } else {
            dezenas_apostadas[i] = dezena;
            i++;
        }
    }
    return true;
}


void apurar_quina() {
    int sorteadas[NUM_SORTEADAS];
    int num_aposta, qtd_apostada;
    int dezenas_apostadas[MAX_APOSTADAS];
    int acertos;

    // Contadores de premiação
    int count_terno = 0;
    int count_quadra = 0;
    int count_quina = 0;

    ler_sorteadas(sorteadas);

    // Loop de apuração das apostas
    while (ler_aposta(&num_aposta, &qtd_apostada, dezenas_apostadas)) {
        acertos = pontuacao(sorteadas, dezenas_apostadas, qtd_apostada);

        // Imprimir e contar pontuação
        if (acertos >= 3) {
            printf("-> Aposta %d: PONTUOU! Acertos: %d\n", num_aposta, acertos);
            if (acertos == 3) {
                printf("   (Terno)\n");
                count_terno++;
            } else if (acertos == 4) {
                printf("   (Quadra)\n");
                count_quadra++;
            } else if (acertos == 5) {
                printf("   (Quina)\n");
                count_quina++;
            }
        } else {
            printf("-> Aposta %d: Nao Pontuou. Acertos: %d\n", num_aposta, acertos);
        }
    }

    // Impressão final dos totais
    printf("RESULTADO FINAL DA APURACAO\n");
    printf("Apostadores com Quina (5 acertos): %d\n", count_quina);
    printf("Apostadores com Quadra (4 acertos): %d\n", count_quadra);
    printf("Apostadores com Terno (3 acertos): %d\n", count_terno);
}


// Função principal que chama as funções das duas questões
int main() {
    // Inicializa a semente para a função rand() para o Craps
    srand(time(NULL));

    // Chama a função do Craps
    // Para evitar que a Quina use o mesmo buffer de entrada,
    // o getchar() no Craps pode ser problemático se o usuário
    // digitar algo inesperado no ENTER, então é bom limpar.
    jogar_craps();

    // Limpa o buffer de entrada após o Craps
    while (getchar() != '\n');

    // Chama a função da Quina
    apurar_quina();

    return 0;
}