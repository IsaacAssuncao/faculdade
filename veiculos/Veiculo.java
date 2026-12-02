// Integrantes: Arthur Barros de Queiroz, Antônio Luiz Rabelo, Isaac Assunção Almeida e Igor Alves Nogueira

// Toda classe em Java começa com a palavra 'class'. 
// O nome do arquivo deve ser obrigatoriamente: Veiculo.java
public class Veiculo {

    // Modificador 'protected': Permite que as classes filhas (Carro e Moto) 
    // tenham acesso direto a esses atributos, mantendo alguma segurança contra o mundo externo.
    protected String marca;
    protected String modelo;
    protected double velocidadeAtual;

    // Construtor da Superclasse: Responsável por inicializar os dados básicos do veículo
    public Veiculo(String marca, String modelo) {
        this.marca = marca;
        this.modelo = modelo;
        this.velocidadeAtual = 0.0; // Todo veículo começa parado (0 km/h)
    }

    // Método comum que será herdado por todos os veículos
    public void acelerar(double incremento) {
        this.velocidadeAtual += incremento;
        System.out.println("Acelerando para: " + velocidadeAtual + " km/h");
    }
}