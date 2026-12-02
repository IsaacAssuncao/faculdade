#include <stdio.h>

int ler_positivo(float *l1, float *l2, float *l3)
{
    printf("Digite as medidas dos lados do triangulo (lado 1, lado 2 e lado 3): ");
    scanf("%f %f %f", l1, l2, l3);
    if(*l1 <= 0 || *l2 <= 0 || *l3 <= 0)
    {
        printf("Digite valores maiores que 0.");
        return 0;
    }
    return 1;
}
void tipo_triangulo(float l1, float l2, float l3)
{  
    if(l1 + l2 <=l3 || l1 + l3 <= l2 || l2 + l3 <= l1)
    {
        printf("Nao forma triangulo.");
    }
    else{
        if(l1 == l2 && l1 == l3)
        {
            printf("Forma um triangulo equilatero.");
        }
        else if (l1 == l2 || l1 == l3 || l2 == l3)
        {
            printf("Forma um triangulo isosceles.");
        }
        else
        {
            printf("Forma um triangulo escaleno.");
        }
        
    }
}

int main()
{
    int flag = 1;
    float l1, l2, l3;
    while(flag)
    {
        if (ler_positivo(&l1, &l2, &l3))
        {
            tipo_triangulo(l1, l2, l3);
        }
        printf("\nDigite 1 se deseja continuar executando o programa ou 0 para parar (1-continua, 0-para): ");
        scanf("%d", &flag);
    }
    return 0;
}