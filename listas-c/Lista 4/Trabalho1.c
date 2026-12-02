#include<stdio.h>

typedef struct
{
    float L;
    float C;
} retangulo;

void ler_retangulo(retangulo *r)
{
    printf("Digite o largura do triangulo: ");
    scanf("%f", &r->L);
    printf("Digite o comprimento do triangulo: ");
    scanf("%f", &r->C);

    if(r->L <= 0 || r->C <= 0)
    {
        printf("Digite valores positivos.");
        return;
    }
}
float area(retangulo *r)
{
    float aux = r->L * r->C;
    return aux;
}
float perimetro(retangulo *r)
{
    float aux = 2 * (r->L + r->C);
    return aux;
}
void mostrar_retangulo(retangulo r)
{
    printf("A area do retangulo e: %.2f\n", area(&r));
    printf("O perimetro do retangulo e: %.2f\n", perimetro(&r));
}
int main(){
    int flag = 1;
    retangulo meu_retangulo;
    while(flag)
    {
        ler_retangulo(&meu_retangulo);
        mostrar_retangulo(meu_retangulo);
        printf("Digite 1 se deseja executar novamente o probloma, e 0 se nao quiser: ");
        scanf("%d", &flag);
    }
    return 0;
}