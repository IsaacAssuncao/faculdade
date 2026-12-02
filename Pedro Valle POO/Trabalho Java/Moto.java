// Integrantes: Arthur Barros de Queiroz, Antônio Luiz Rabelo, Isaac Assunção Almeida e Igor Alves Nogueira

// O nome do arquivo deve ser obrigatoriamente: Moto.java
public class Moto extends Veiculo {

    // Atributo exclusivo de Moto
    private int cilindradas;

    public Moto(String marca, String modelo, int cc) {
        super(marca, modelo); // Reaproveita a lógica de marca e modelo do Pai
        this.cilindradas = cc;
    }

    // A anotação '@Override' indica que estamos SOBRESCREVENDO (modificando) 
    // um método que veio herdado da superclasse 'Veiculo'.
    @Override
    public void acelerar(double incremento) {
        // Regra de negócio fictícia: A moto acelera 1.5x mais rápido que um veículo comum.
        // Usamos 'super.acelerar(...)' para aproveitar o comportamento original do pai 
        // alterando apenas o valor do incremento.
        super.acelerar(incremento * 1.5);
    }

    // Método exclusivo da Moto
    public void empinar() {
        System.out.println("Empinando a moto de " + cilindradas + "cc com cuidado!");
    }
}