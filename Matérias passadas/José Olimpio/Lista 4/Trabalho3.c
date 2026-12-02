#include <stdio.h>

#define r 3.14

typedef struct 
{
    float raio;
    float altura;
} cilindro;

void limpar_bufer()
{
    int c;
    while((c = getchar ()) != '\n' && c!= EOF);
}

void ler_raio_altura(cilindro *c)
{
    int leitura_ok;

    do
    {
        printf("\nDigite o raio: ");
        leitura_ok = scanf("%f", &c->raio);

        if(leitura_ok == 0)
        {
            printf("ERRO: Digite numeros, nao letras para o raio.\n");
            limpar_bufer();
        }
        else if(c->raio <= 0) 
        {
            printf("ERRO: Digite numeros maiores que 0 para o raio.\n");
        }
    } while (leitura_ok == 0 || c->raio <= 0);

    do
    {
        printf("Digite a altura: ");
        leitura_ok = scanf("%f", &c->altura); 

        if(leitura_ok == 0) 
        {
            printf("ERRO: Digite numeros, nao letras para a altura.\n");
            limpar_bufer();
        }
        else if(c->altura <= 0)
        {
            printf("ERRO: Digite numeros maiores que 0 para a altura.\n");
        }
    } while (leitura_ok == 0 || c->altura <= 0);
}

float area_lateral(cilindro *c)
{
    float areal = 2 * r * c->raio * c->altura;
    return areal;
}

float area_total(cilindro *c)
{
    float areat = 2 * r * c->raio * (c->altura + c->raio);
    return areat;
}

float volume(cilindro *c)
{
    float volume = r * c->raio * c->raio * c->altura;
    return volume;
}

void mostrar_valores(cilindro c)
{
    printf("A areal lateral do cilindro e: %.2f\n", area_lateral(&c));

    printf("A areal total do cilindro e: %.2f\n", area_total(&c));

    printf("O volume do cilindro e: %.2f\n", volume(&c));
}
int main()
{
    int flag = 1;

    int ler_flag;

    cilindro meu_cilindro;

    while(flag)
    {
        ler_raio_altura(&meu_cilindro);
        mostrar_valores(meu_cilindro);

        do
        {
            printf("\nDigite 1 se deseja executar novamente o programa, e 0 para encerrar: ");
            ler_flag = scanf("%d", &flag);

            if(ler_flag == 0)
            {
                printf("\nERRO: Digite numeros, nao caracteres.\n");
                limpar_bufer();
            }
            else if(flag != 0 && flag != 1)
            {
                printf("\nERRO: Digite apenas 1 ou 0.\n");
            }
        } while(ler_flag == 0 || (flag != 0 && flag != 1));
        
    }

  return 0;
}