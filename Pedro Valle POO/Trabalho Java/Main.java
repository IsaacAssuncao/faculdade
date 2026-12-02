// Integrantes: Arthur Barros de Queiroz, Antônio Luiz Rabelo, Isaac Assunção Almeida e Igor Alves Nogueira

// O nome do arquivo deve ser obrigatoriamente: Main.java
public class Main {
    
    // O método main é a porta de entrada de qualquer aplicação Java
    public static void main(String[] args) {
        
        // Criando instâncias (objetos) reais
        Carro meuCarro = new Carro("Toyota", "Corolla", "Flex");
        Moto minhaMoto = new Moto("Honda", "CB600F", 600);

        // --- DEMONSTRANDO O POLIMORFISMO ---
        // Conceito chave: Uma variável do tipo da Superclasse (Veiculo) 
        // pode armazenar objetos de qualquer uma de suas subclasses (Carro ou Moto).
        Veiculo[] frota = {meuCarro, minhaMoto};

        System.out.println("=== INÍCIO DOS TESTES DA FROTA ===");

        // Laço de repetição percorrendo a frota de veículos de forma genérica
        for (Veiculo v : frota) {
            System.out.println("\nTestando o veículo: " + v.modelo);
            
            // Polimorfismo em ação: 
            // O Java é inteligente o bastante para decidir em TEMPO DE EXECUÇÃO 
            // qual método 'acelerar' deve chamar. 
            // O carro chamará o acelerar normal, e a moto chamará o acelerar sobrescrito (mais rápido)!
            v.acelerar(10); 
        }
        
        System.out.println("\n=== FIM DOS TESTES ===");
    }
}