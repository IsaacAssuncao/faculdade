#include <stdio.h>
#include <string.h>

char pilha[13];
int topo = -1;
void push(char c)
{
    pilha[++topo] = c;
}

char pop()
{
    if(topo == -1)
    {
        printf("Topo cheio\n");
        return 0;
    }
    topo--;
    return 1;
}

int main()
{
    char expressao[13] = "(3 + (2 * 4))";
    int balanceado;
    
    for (int i = 0; expressao[i] != '\0'; i++)
    {
        if (expressao[i] == '(')
        {
            push('(');
        }
        else if (expressao[i] == ')')
        {
            if (!pop())
            {
                balanceado = 0;
                break;
            }
        }
    }

    if (topo != -1)
        balanceado = 0;

    if (balanceado)
        printf("Parenteses balanceados\n");
    else
        printf("Parenteses desbalanceados\n");

    return 0;
}
