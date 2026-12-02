print("BEM VINDO, ESTA É UMA CALCULADORA.")

numero1 = float(input("DIGITE O PRIMEIRO NUMERO: "))

operacao = input("DIGITE A OPERAÇÃO QUE DESEJA FAZER, (+, -, /, *): ")

numero2 = float(input("DIGITE O SEGUNDO NUMERO: "))

if operacao == "+":

    resultado = numero1 + numero2

    print("O resultado é: ",resultado)

elif operacao == "-":

    resultado = numero1 - numero2

    print("O resultado é: ",resultado)

elif operacao == "/":

    resultado = numero1 / numero2

    print("O resultado é: ",resultado)
elif operacao == "*":

    resultado = numero1 * numero2

    print("O resultado é: ",resultado)

else:
    print("Resultado inválido")