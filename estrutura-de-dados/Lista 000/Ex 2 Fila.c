#include <stdio.h>
#include <string.h>

#define MAX 100
#define TAM_NOME 50

char fila[MAX][TAM_NOME];

int tamanho = 0;
int inicio = 0;
int fim = 0;

void enqueue(char nome[])
{
    if (tamanho == MAX)
    {
        printf("Fila cheia!\n");
        return;
    }

    strcpy(fila[fim], nome);
    fim++;
    tamanho++;
}

void dequeue()
{
    if (tamanho == 0)
    {
        printf("Fila vazia!\n");
        return;
    }
    printf("Proximo da fila: %s\n", fila[inicio]);
    inicio++;
    tamanho--;
}

void mostrarFila()
{
    if (tamanho == 0)
    {
        printf("Fila vazia!\n");
        return;
    }

    printf("Fila atual:\n");
    for (int i = inicio; i < fim; i++)
    {
        printf("- %s\n", fila[i]);
    }
}

int main()
{
    int opcao = 1;
    char nome[TAM_NOME];
    while(opcao)
    {
        printf("1) Adicionar documento  2) Imprimir próximo  3) Ver fila  0) Sair: ");
        scanf("%d", &opcao);
        if(opcao == 0)
        {
            printf("Fechando a fila por hoje.\n");
        }
        else if(opcao == 1)
        {
            printf("Por favor, digite seu nome: ");
            scanf("%s", nome);
            enqueue(nome);
        }
        else if(opcao == 2)
        {
            dequeue();
        }
        else if(opcao == 3)
        {
            mostrarFila();
        }
        else
        {
            printf("Digite um número válido, (0, 1, 2 ou 3).\n");
        }
    }
    return 0;
}