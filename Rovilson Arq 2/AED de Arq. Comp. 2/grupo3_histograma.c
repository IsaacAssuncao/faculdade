/*
 * Histograma sequencial e paralelo — AED Arquitetura de Computadores II.
 *
 * Compilar:
 *   gcc -O2 -std=c11 -pthread grupo3_histograma.c -o histograma
 * Executar (Linux ou Cloud Shell):
 *   ./histograma
 * Executar (PowerShell):
 *   .\histograma.exe
 *
 * Integrantes: Antonio (7) + Isaac (5) + Igor (4) + Leonardo (8)
 * N = (7 + 5 + 4 + 8) x 10000 = 240000
 */
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>

/* Primeiros nomes. A quantidade de letras de cada um entra na conta de N. */
#define NOMES_DO_GRUPO "Antonio + Isaac + Igor + Leonardo"
/* Quantidade de valores que o programa vai contar. */
#define N 240000
/* Cada valor e um numero de 0 a 255, entao existem 256 contadores. */
#define BINS 256
/* O tempo exibido e a media destas repeticoes, nao uma corrida so. */
#define REPETICOES 30
/* Maior numero de threads que a comparacao usa. */
#define MAX_THREADS 8

/* O que uma thread precisa receber: os dados, o histograma dela e o intervalo. */
typedef struct {
    const int *dados;
    int *hist;
    int inicio;
    int fim;
} Tarefa;

static int dados[N];

/* Converte a marcacao do relogio para milissegundos. */
static double diferenca_ms(struct timespec inicio, struct timespec fim) {
    return (fim.tv_sec - inicio.tv_sec) * 1000.0 +
           (fim.tv_nsec - inicio.tv_nsec) / 1000000.0;
}

/* Cria os 240000 valores, sempre os mesmos, cada um entre 0 e 255. */
static void gerar_dados(void) {
    uint32_t estado = 123456789u;
    int i;
    for (i = 0; i < N; ++i) {
        estado = 1664525u * estado + 1013904223u;
        dados[i] = (int)((estado >> 16) % BINS);
    }
}

/* Soma os 256 contadores. Se a contagem estiver certa, o total e N. */
static int soma_frequencias(const int hist[BINS]) {
    int soma = 0;
    int i;
    for (i = 0; i < BINS; ++i)
        soma += hist[i];
    return soma;
}

/*
 * Conta todos os valores sozinha, do primeiro ao ultimo, num unico vetor.
 * A dependencia esta no incremento do contador, nao na leitura de dados[i].
 * dados[] so e lido, entao essas leituras podem ser divididas entre threads.
 */
static void histograma_sequencial(int hist[BINS]) {
    int i;
    for (i = 0; i < BINS; ++i)
        hist[i] = 0;
    for (i = 0; i < N; ++i) {
        int valor = dados[i];
        /* RAW: a leitura usa o valor escrito na passagem anterior
           que caiu neste mesmo hist[valor]. */
        int antigo = hist[valor];
        /* WAR: esta escrita precisa acontecer depois da leitura de antigo.
           WAW: outra passagem no mesmo contador tambem escreve aqui.
           Sem ordem, um dos incrementos se perde. */
        hist[valor] = antigo + 1;
    }
}

/*
 * Uma thread conta somente o seu pedaco e anota no histograma dela.
 * Como cada thread escreve no proprio vetor, o RAW, o WAR e o WAW do
 * contador nao cruzam threads. Dentro da thread a ordem continua
 * sequencial, entao a contagem local permanece correta.
 */
static void *trabalho_paralelo(void *arg) {
    Tarefa *tarefa = (Tarefa *)arg;
    int i;
    for (i = tarefa->inicio; i < tarefa->fim; ++i) {
        int valor = tarefa->dados[i];
        int antigo = tarefa->hist[valor]; /* RAW no histograma privado */
        tarefa->hist[valor] = antigo + 1; /* WAR e WAW, so nesta thread */
    }
    return NULL;
}

/* Reparte o vetor, liga as threads, espera todas e junta as contagens. */
static void histograma_paralelo(int resultado[BINS], int num_threads) {
    int locais[MAX_THREADS][BINS] = {{0}};
    pthread_t threads[MAX_THREADS];
    Tarefa tarefas[MAX_THREADS];
    int t, b;

    for (t = 0; t < num_threads; ++t) {
        tarefas[t].dados = dados;
        tarefas[t].hist = locais[t];
        tarefas[t].inicio = t * N / num_threads;
        tarefas[t].fim = (t + 1) * N / num_threads;
        if (pthread_create(&threads[t], NULL, trabalho_paralelo, &tarefas[t]) != 0) {
            fprintf(stderr, "Erro ao criar thread.\n");
            exit(EXIT_FAILURE);
        }
    }

    for (t = 0; t < num_threads; ++t) {
        if (pthread_join(threads[t], NULL) != 0) {
            fprintf(stderr, "Erro ao aguardar thread.\n");
            exit(EXIT_FAILURE);
        }
    }

    /* Reducao depois do join: a escrita de cada thread ja terminou.
       RAW: resultado[b] le o parcial que a thread t produziu. */
    for (b = 0; b < BINS; ++b) {
        resultado[b] = 0;
        for (t = 0; t < num_threads; ++t)
            resultado[b] += locais[t][b];
    }
}

/* Repete a contagem 30 vezes e devolve a media do tempo, em milissegundos. */
static double medir(void (*sequencial)(int[BINS]), int num_threads) {
    double total = 0.0;
    int r;
    for (r = 0; r < REPETICOES; ++r) {
        int hist[BINS];
        struct timespec inicio, fim;
        clock_gettime(CLOCK_MONOTONIC, &inicio);
        if (sequencial != NULL)
            sequencial(hist);
        else
            histograma_paralelo(hist, num_threads);
        clock_gettime(CLOCK_MONOTONIC, &fim);
        if (soma_frequencias(hist) != N) {
            fprintf(stderr, "Erro: a soma das frequencias nao corresponde a N.\n");
            exit(EXIT_FAILURE);
        }
        total += diferenca_ms(inicio, fim);
    }
    return total / REPETICOES;
}

/* Mostra os nomes, mede o sequencial e compara com 1, 2, 4 e 8 threads. */
int main(void) {
    const int configuracoes[] = {1, 2, 4, 8};
    double tempo_seq;
    int i;

    gerar_dados();
    tempo_seq = medir(histograma_sequencial, 0);

    printf("Integrantes: %s\n", NOMES_DO_GRUPO);
    printf("Letras: Antonio = 7, Isaac = 5, Igor = 4, Leonardo = 8\n");
    printf("N = (7 + 5 + 4 + 8) x 10000 = %d\n", N);
    printf("Repeticoes por medicao: %d\n", REPETICOES);
    printf("Configuracao;Tempo (ms);Speedup\n");
    printf("Sequencial;%.4f;1.0000\n", tempo_seq);

    for (i = 0; i < 4; ++i) {
        int threads = configuracoes[i];
        double tempo = medir(NULL, threads);
        printf("%d %s;%.4f;%.4f\n", threads,
               threads == 1 ? "thread" : "threads",
               tempo, tempo_seq / tempo);
    }

    printf("Validacao: a soma das frequencias e igual a %d.\n", N);
    printf("Speedup = tempo sequencial / tempo paralelo.\n");
    printf("Lei de Amdahl classica nao produz speedup abaixo de 1. ");
    printf("Se a medicao ficar abaixo de 1, o custo de criar e esperar as threads ");
    printf("e maior do que o ganho de contar %d valores.\n", N);
    return 0;
}
