import java.io.*;
import java.net.*;
import java.nio.charset.StandardCharsets;
import java.util.Random;
import java.util.concurrent.CopyOnWriteArrayList;

/**
 * Servidor do jogo de adivinhação (TCP + threads).
 *
 * Protocolo (texto UTF-8, uma mensagem por linha):
 *   Cliente  -> "450" | "SAIR"
 *   Servidor -> BEM_VINDO ... | MAIOR | MENOR | ERRO ... | ACERTOU
 *               | VENCEDOR IP=... HOST=... NUMERO=... PORTA=...
 */
public class Servidor {

    private static final int PORTA = 5000;
    private static final int MIN = 0;
    private static final int MAX = 1000;

    private static final CopyOnWriteArrayList<Jogador> jogadores =
            new CopyOnWriteArrayList<>();

    // Protege: numeroSecreto, encerrado, mensagemFinal e a entrada de jogadores.
    private static final Object travaJogo = new Object();

    private static int numeroSecreto;
    private static boolean encerrado = false;
    private static String mensagemFinal;

    public static void main(String[] args) throws IOException {
        // TODO 1: sorteio UMA VEZ, entre 0 e 1000 inclusive.
        // -Dnumero=N existe SOMENTE para testes; sem ele o sorteio é aleatório.
        String fixo = System.getProperty("numero");
        if (fixo != null) {
            numeroSecreto = Integer.parseInt(fixo.trim());
            System.out.println("[TESTE] Número secreto fixado por -Dnumero.");
        } else {
            numeroSecreto = new Random().nextInt(MAX - MIN + 1) + MIN; // 0..1000
        }

        try (ServerSocket servidor = new ServerSocket(PORTA)) {
            System.out.println("Servidor na porta " + PORTA);

            while (true) {
                try {
                    Socket socket = servidor.accept();
                    // TODO 2: um Jogador (Runnable) por conexão, cada um em sua Thread.
                    Jogador jogador = new Jogador(socket);
                    new Thread(jogador, "jogador-" + socket.getRemoteSocketAddress()).start();
                } catch (IOException e) {
                    // Falha em UMA conexão não pode derrubar o servidor.
                    System.out.println("Erro ao aceitar conexão: " + e.getMessage());
                }
            }
        }
    }

    private static void enviarParaTodos(String mensagem) {
        // TODO 3: percorrer jogadores e enviar a mensagem.
        for (Jogador j : jogadores) {
            j.enviar(mensagem);
        }
    }

    private static class Jogador implements Runnable {
        private final Socket socket;
        private final PrintWriter saida;
        private final String ip;
        private final int portaRemota;
        // Resolvido dentro da thread do jogador para que um DNS lento
        // não trave o laço accept() do servidor.
        private volatile String hostname;

        Jogador(Socket socket) throws IOException {
            this.socket = socket;
            this.saida = new PrintWriter(new OutputStreamWriter(
                    socket.getOutputStream(), StandardCharsets.UTF_8), true);
            this.ip = socket.getInetAddress().getHostAddress();
            this.portaRemota = socket.getPort();
            this.hostname = this.ip; // valor provisório
        }

        // Evita que duas threads escrevam simultaneamente neste cliente.
        synchronized void enviar(String mensagem) {
            saida.println(mensagem);
        }

        /** Fecha a conexão sem lançar exceção. */
        void fechar() {
            try {
                socket.close();
            } catch (IOException ignorado) {
            }
        }

        @Override
        public void run() {
            try (Socket conexao = socket;
                 BufferedReader entrada = new BufferedReader(new InputStreamReader(
                         conexao.getInputStream(), StandardCharsets.UTF_8))) {

                hostname = socket.getInetAddress().getHostName();

                // TODO 4: registrar o jogador (ou informar resultado a quem chegou tarde).
                synchronized (travaJogo) {
                    if (encerrado) {
                        enviar(mensagemFinal);
                        return;
                    }
                    jogadores.add(this);
                    enviar("BEM_VINDO Digite um número entre " + MIN + " e " + MAX);
                }
                System.out.println("Conectou: " + ip + ":" + portaRemota
                        + " (" + jogadores.size() + " jogador(es))");

                String linha;
                while ((linha = entrada.readLine()) != null) {
                    // TODO 5: SAIR, conversão e validação do palpite.
                    String texto = linha.trim();

                    if (texto.equalsIgnoreCase("SAIR")) {
                        break; // encerra apenas esta conexão
                    }

                    int palpite;
                    try {
                        if (!texto.matches("\\d{1,9}")) {
                            throw new NumberFormatException(texto);
                        }
                        palpite = Integer.parseInt(texto);
                    } catch (NumberFormatException e) {
                        enviar("ERRO Digite um inteiro entre " + MIN + " e " + MAX);
                        continue;
                    }
                    if (palpite < MIN || palpite > MAX) {
                        enviar("ERRO Digite um inteiro entre " + MIN + " e " + MAX);
                        continue;
                    }

                    // TODO 6: verificação do palpite atômica.
                    synchronized (travaJogo) {
                        if (encerrado) {
                            // A partida já acabou; este jogador já recebeu o VENCEDOR.
                            // Nenhum palpite pode mudar o resultado.
                            break;
                        }
                        if (palpite < numeroSecreto) {
                            enviar("MAIOR");
                        } else if (palpite > numeroSecreto) {
                            enviar("MENOR");
                        } else {
                            encerrado = true;
                            mensagemFinal = "VENCEDOR IP=" + ip + " HOST=" + hostname
                                    + " NUMERO=" + numeroSecreto + " PORTA=" + portaRemota;
                            System.out.println(mensagemFinal);
                            enviar("ACERTOU");
                            enviarParaTodos(mensagemFinal);
                            // Libera as threads bloqueadas em readLine(): fecha todos.
                            for (Jogador j : jogadores) {
                                j.encerrarConexao();
                            }
                            break;
                        }
                    }
                }
            } catch (IOException e) {
                System.out.println("Conexão encerrada: " + ip + ":" + portaRemota);
            } finally {
                // TODO 7: remover o jogador da lista.
                jogadores.remove(this);
                System.out.println("Desconectou: " + ip + ":" + portaRemota
                        + " (" + jogadores.size() + " jogador(es))");
            }
        }

        /**
         * Fim de partida: encerra a escrita (FIN) para que a mensagem final seja
         * entregue antes do fechamento, e a leitura, para destravar o readLine().
         */
        void encerrarConexao() {
            try {
                socket.shutdownOutput();
            } catch (IOException ignorado) {
            }
            try {
                socket.shutdownInput();
            } catch (IOException ignorado) {
            }
        }
    }
}
