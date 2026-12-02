#include <stdio.h>
#include <math.h>

#define r 3.14

typedef struct 
{
    float raio;

} esfera;

void leitura(esfera *c)
{
    do{
        printf("\nDigite o raio da esfera: ");
        scanf("%f", &c->raio);

        if(c->raio <= 0)
        {
            printf("\nDigite um numero maior que 0.\n");
        }
    } while(c->raio <= 0) ;
}

float area(esfera *c)
{
    float area = 4 * r * pow(c->raio, 2);
    return area;
}

float volume(esfera *c)
{
    float volume = 4 * r * pow(c->raio, 3) / 3;
    return volume;
}

void mostrar_esfera(esfera c)
{
    printf("A area da esfera e: %.2f\n", area(&c));

    printf("O volume da esfera e: %.2f\n", volume(&c));
}
int main()
{
    int flag = 1;
    esfera minha_esfera;

    while(flag)
    {
        leitura(&minha_esfera);
        mostrar_esfera(minha_esfera);
        printf("\nDigite 1 se deseja executar novamente o probloma, e 0 se nao quiser: ");
        scanf("%d", &flag);
    }
    return 0;
}