import java.io.*;
import java.net.*;
import java.nio.charset.StandardCharsets;
import java.util.Scanner;

public class Cliente {

    private static volatile boolean encerrado = false;

    public static void main(String[] args) throws IOException {
        String servidor = args.length > 0 ? args[0] : "localhost";

        try (Socket socket = new Socket(servidor, 5000);
             BufferedReader entrada = new BufferedReader(new InputStreamReader(
                     socket.getInputStream(), StandardCharsets.UTF_8));
             PrintWriter saida = new PrintWriter(new OutputStreamWriter(
                     socket.getOutputStream(), StandardCharsets.UTF_8), true);
             Scanner teclado = new Scanner(System.in, StandardCharsets.UTF_8)) {

            // Thread exclusiva de recepção: mostra mensagens do servidor
            // imediatamente, mesmo com o main bloqueado aguardando digitação.
            Thread receptor = new Thread(() -> {
                boolean venceu = false;
                try {
                    String linha;
                    // TODO 8
                    while ((linha = entrada.readLine()) != null) {
                        System.out.println("[servidor] " + linha);
                        if (linha.startsWith("VENCEDOR")) {
                            venceu = true;
                            encerrado = true;
                            break;
                        }
                    }
                    if (!venceu && !encerrado) {
                        System.out.println("Conexão com o servidor encerrada.");
                    }
                } catch (Exception e) {
                    if (!encerrado) {
                        System.out.println("Recepção encerrada.");
                    }
                } finally {
                    encerrado = true;
                    System.out.flush();
                    // O main pode estar bloqueado no teclado; encerra o processo
                    // para que o anúncio não dependa de ENTER.
                    System.exit(0);
                }
            });
            receptor.setDaemon(true);
            receptor.start();

            System.out.println("Digite um número de 0 a 1000 ou SAIR.");

            // TODO 9
            while (!encerrado && teclado.hasNextLine()) {
                String linha = teclado.nextLine();
                if (encerrado) {
                    break;
                }
                saida.println(linha);
                if (linha.trim().equalsIgnoreCase("SAIR")) {
                    encerrado = true; // saída voluntária: evita mensagens espúrias
                    break;
                }
            }
        }
    }
}
