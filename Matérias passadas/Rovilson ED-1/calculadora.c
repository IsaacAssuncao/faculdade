#include <stdio.h>

int main() {
    char operacao;
    double num1, num2, resultado;

    printf("--- CALCULADORA EM C ---\n");
    printf("Escolha uma operacao (+, -, *, /): ");
    scanf(" %c", &operacao); // O espaço antes de %c serve para ignorar quebras de linha anteriores

    printf("Digite o primeiro numero: ");
    scanf("%lf", &num1);
    printf("Digite o segundo numero: ");
    scanf("%lf", &num2);

    switch (operacao) {
        case '+':
            resultado = num1 + num2;
            printf("Resultado: %.2lf + %.2lf = %.2lf\n", num1, num2, resultado);
            break;
            
        case '-':
            resultado = num1 - num2;
            printf("Resultado: %.2lf - %.2lf = %.2lf\n", num1, num2, resultado);
            break;
            
        case '*':
            resultado = num1 * num2;
            printf("Resultado: %.2lf * %.2lf = %.2lf\n", num1, num2, resultado);
            break;
            
        case '/':
            // Tratamento para evitar divisão por zero
            if (num2 != 0) {
                resultado = num1 / num2;
                printf("Resultado: %.2lf / %.2lf = %.2lf\n", num1, num2, resultado);
            } else {
                printf("Erro: Divisao por zero nao eh permitida!\n");
            }
            break;
            
        default:
            printf("Erro: Operacao invalida!\n");
    }

    return 0;
}