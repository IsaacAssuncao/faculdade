// Integrantes: Arthur Barros de Queiroz, Antônio Luiz Rabelo, Isaac Assunção Almeida e Igor Alves Nogueira

// O nome do arquivo deve ser obrigatoriamente: Carro.java
// A palavra-chave 'extends' faz o Carro herdar tudo o que 'Veiculo' tem (reutilização de código)
public class Carro extends Veiculo {

    // Atributo exclusivo de Carro (uma moto não tem tipo de combustível da mesma forma aqui)
    private String tipoCombustivel;

    // Construtor da Subclasse
    public Carro(String marca, String modelo, String combustivel) {
        
        // A palavra 'super()' chama obrigatoriamente o construtor da superclasse (Veiculo).
        // REGRA DO JAVA: O 'super' deve ser SEMPRE a primeira linha do construtor da filha!
        super(marca, modelo); 
        
        this.tipoCombustivel = combustivel;
    }

    // Método exclusivo da classe Carro (não existe em Veiculo)
    public void ligarArCondicionado() {
        System.out.println("Ar condicionado ligado no modelo: " + modelo);
    }
}