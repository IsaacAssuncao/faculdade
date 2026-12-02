# Jogo de adivinhação com sockets TCP e threads — Redes de Computadores II

## Integrantes do grupo

| Nome completo |
| ------------- |
| Adryan Gabriel Borges Rocha |
| Arthur Barros de Queiroz |
| Isaac Assunção Almeida |
| Kauan Dalat |
| Maria Luísa Leite Silveira |

## Descrição

Aplicação cliente-servidor em Java (TCP, interface de terminal). O servidor sorteia **um** número inteiro
de 0 a 1000 (inclusive) e vários clientes disputam o mesmo número. Cada conexão é atendida por uma thread.
O primeiro acerto encerra a partida e o servidor anuncia IP, hostname e número sorteado a **todos** os clientes.

## Como compilar e executar

Requisitos: JDK 11 ou superior (`java -version` e `javac -version`). A porta TCP **5000** precisa estar livre.
Abra o terminal na pasta que contém `Servidor.java` e `Cliente.java` (no Windows, PowerShell ou Prompt de Comando).

### 1. Entrar na pasta dos fontes

```bash
cd caminho/da/pasta/extraida
```

### 2. Compilar

```bash
javac Servidor.java Cliente.java
```

Se o comando terminar sem mensagem, a compilação foi bem-sucedida. São gerados `Servidor.class`, `Servidor$Jogador.class` e `Cliente.class`.

### 3. Abrir quatro terminais

Deixe os quatro na mesma pasta dos fontes. Um terminal é o servidor; os outros três são os clientes.

### 4. Iniciar o servidor (terminal 1)

```bash
java Servidor
```

A saída esperada é:

```text
Servidor na porta 5000
```

O número secreto é sorteado uma vez, entre 0 e 1000 (inclusive), e **não** aparece nesse log. Mantenha esse terminal aberto.

### 5. Iniciar três clientes (terminais 2, 3 e 4)

Em cada um dos três terminais:

```bash
java Cliente localhost
```

Cada cliente mostra:

```text
Digite um número de 0 a 1000 ou SAIR.
[servidor] BEM_VINDO Digite um número entre 0 e 1000
```

No servidor, cada conexão aparece como `Conectou: ...`.

Se os clientes estiverem em outros computadores, use o IP da máquina do servidor no lugar de `localhost` (exemplo: `java Cliente 192.168.1.10`) e libere a porta 5000 no firewall.

### 6. Enviar palpites e conferir as respostas

Digite um número de 0 a 1000 e pressione Enter. A resposta aparece **somente** no cliente que palpitou:

| O que digitar | Resposta no mesmo cliente | Significado |
| ------------- | ------------------------- | ----------- |
| número menor que o secreto | `[servidor] MAIOR` | o secreto é maior |
| número maior que o secreto | `[servidor] MENOR` | o secreto é menor |
| texto, vazio ou fora de 0–1000 | `[servidor] ERRO Digite um inteiro entre 0 e 1000` | palpite inválido; a partida continua |
| `SAIR` | o cliente encerra | só essa pessoa sai; os outros continuam |

Os outros clientes não recebem `MAIOR`, `MENOR` nem `ERRO` de um palpite alheio.

### 7. Acertar o número e ver o anúncio em todos

Quando um cliente digita o número secreto:

- esse cliente recebe `[servidor] ACERTOU` e, em seguida, o anúncio;
- os outros dois recebem o mesmo anúncio na hora, mesmo que estejam parados sem digitar nada e sem pressionar Enter;
- o texto é idêntico para os três, no formato:

```text
[servidor] VENCEDOR IP=127.0.0.1 HOST=... NUMERO=... PORTA=...
```

`IP` é o endereço de quem acertou, `HOST` é o nome da máquina (se a rede não resolver o nome, aparece o próprio IP), `NUMERO` é o valor sorteado e `PORTA` é a porta da conexão do vencedor, o que distingue vários clientes no mesmo computador. Os três processos de cliente encerram sozinhos depois do anúncio.

### 8. Nova partida

Feche o servidor com Ctrl+C e inicie de novo com `java Servidor`. Cada execução sorteia outro número. Depois, abra os clientes outra vez.

## Protocolo (texto UTF-8, uma mensagem por linha)

| Origem   | Mensagem                                                   | Significado                              |
| -------- | ---------------------------------------------------------- | ---------------------------------------- |
| Cliente  | `450`                                                      | Palpite                                  |
| Cliente  | `SAIR`                                                     | Desconectar (só este cliente)            |
| Servidor | `BEM_VINDO Digite um número entre 0 e 1000`                | Início da participação                   |
| Servidor | `MAIOR` / `MENOR`                                          | Número secreto maior / menor que o palpite |
| Servidor | `ERRO Digite um inteiro entre 0 e 1000`                    | Entrada inválida ou fora do intervalo    |
| Servidor | `ACERTOU`                                                  | Enviado só ao cliente que acertou        |
| Servidor | `VENCEDOR IP=127.0.0.1 HOST=localhost NUMERO=637 PORTA=52188` | Fim da partida, enviado a todos       |

## Como funciona

**Threads.** No servidor, o laço principal só executa `accept()`; cada conexão ganha uma thread
(`Jogador`), então um cliente parado não bloqueia os demais. No cliente, uma thread exclusiva lê o
socket e imprime as mensagens na hora; a thread principal fica bloqueada no teclado. Sem essa
separação, o anúncio do vencedor só apareceria depois que o jogador digitasse algo.

**Vencedor único.** Registro de jogadores, verificação do palpite, marcação de `encerrado` e montagem
da mensagem final ocorrem dentro de `synchronized (travaJogo)`. Se dois clientes acertam "ao mesmo
tempo", a trava os serializa: o primeiro define o vencedor e, quando o segundo obtém a trava,
`encerrado` já é `true` e o palpite dele é descartado. Como a entrada de novos jogadores usa a mesma
trava, ninguém entra "no meio" entre a definição do vencedor e o anúncio. `CopyOnWriteArrayList`
permite percorrer a lista durante entradas/saídas, mas **não** garante o vencedor único — quem garante
é a `travaJogo`.

**Fim da partida.** Após enviar `VENCEDOR` a todos, o servidor encerra a escrita (`shutdownOutput`, para
garantir a entrega da mensagem) e a leitura (`shutdownInput`, para destravar as threads bloqueadas em
`readLine()`). O servidor continua ativo: quem conecta depois recebe o `VENCEDOR` e é desconectado,
sem iniciar nova disputa.

**Entradas inválidas e desconexões.** Texto, linha vazia, sinal (`-5`, `+7`), decimais e números fora de
0–1000 recebem `ERRO`. `readLine()` retornando `null` (cliente caiu) e `IOException` são tratados
na thread do próprio jogador, que é removido da lista; o servidor segue ativo.

**IP, hostname e porta.** O IP vem de `getHostAddress()`; o hostname, de `getHostName()` (resolução
reversa de DNS). Se a rede não resolve o nome, o Java devolve o próprio IP — resultado aceitável. Em
`localhost` o IP é `127.0.0.1`; o `HOST` pode ser `localhost` ou o próprio `127.0.0.1`, conforme o
sistema resolver o nome reverso. A porta remota (`PORTA=`) distingue vários clientes rodando na mesma
máquina. A resolução do hostname é feita dentro da thread do jogador para que um DNS lento não trave
o `accept()`.
