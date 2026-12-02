#include <stdio.h>
#include <string.h>

char pilha[50];
char topo = -1;
void push(char c)
{
    if(topo == 49)
    {
        printf("Pilha cheia\n");
        return;
    }
    pilha[++topo] = c;
}

char pop()
{
    if(topo == -1)
    {
        printf("Topo cheio\n");
    }
    return pilha[topo--];
}

int main()
{
    char palavra[50];
    scanf("%s", palavra);
    
    int tamanho = strlen(palavra);
    for(int i = 0; i < tamanho; i++)
    {
        push(palavra[i]);
    }
    
    for(int i = 0; i < tamanho; i++)
    {
        if(palavra[i] != pop())
        {
            printf("Não é palindromo\n");
            return 0;
        }
    }
    printf("É palindromo\n");

    return 0;
}
