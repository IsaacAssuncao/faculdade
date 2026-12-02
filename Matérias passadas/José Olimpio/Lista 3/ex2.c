#include <stdio.h>

int extrair_digito(int *numconta)
{
    printf("Digite o numero da conta bancaria: ");
    scanf("%d", numconta);
    if(*numconta < 10000 || *numconta > 99999)
    {
        printf("Programa encerrado.");
        return 0;
    }
    return 1;
}
int extrair_numero(int numconta, int aux[4])
{
    int aux2 = 1000, aux3;
    int digito_real = numconta % 10;
    aux3 = numconta;
    aux3 = aux3 / 10;
    for(int i = 0; i < 4; i++)
    {
        aux[i] = aux3 / aux2;
        aux3 = aux3 % aux2;
        aux2 = aux2 / 10;
    }
    return digito_real;
}
int calcular_digito(int aux[4])
{
    int aux2 = 5, soma = 0;
    for(int i = 0; i < 4; i++)
    {
        soma += aux[i] * aux2;
        aux2 -= 1;
    }
    int resultado = soma % 11;
    resultado = 11 - resultado;
    if (resultado == 10 || resultado == 11)
    {
        resultado = 0;
    }
    return resultado;
}
void verificador_digito_correto(int digito_real, int digito_calculado)
{
    if(digito_real == digito_calculado)
    {
        printf("Digito verificador correto.");
    }
    else{
        printf("Digito verificador incorreto.");
    }
}

int main()
{
    int numconta; 
    int aux[4];
    int digito_verificador_real;
    int digito_calculado;
   
    if (!extrair_digito(&numconta)) 
    {
        return 0; 
    }
    
    digito_verificador_real = extrair_numero(numconta, aux);
    
     digito_calculado = calcular_digito(aux);
    
    verificador_digito_correto(digito_verificador_real, digito_calculado);
}