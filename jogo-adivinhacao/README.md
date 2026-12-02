# Jogo de adivinhação

Cliente e servidor em Java. O servidor sorteia um número de 0 a 1000 e atende cada jogador em uma thread. O primeiro acerto encerra a partida e o resultado é anunciado a todos os clientes. A mesma aplicação sobe em um contêiner Docker.

Grupo: Adryan Gabriel Borges Rocha, Arthur Barros de Queiroz, Isaac Assunção Almeida, Kauan Dalat e Maria Luísa Leite Silveira.

## Executar com Java

Requisito: JDK 11 ou superior. A porta TCP 5000 precisa estar livre.

```powershell
javac Servidor.java Cliente.java
java Servidor
```

Em outros terminais, na mesma pasta:

```powershell
java Cliente
```

## Executar o servidor no Docker

Requisito: Docker Desktop em execução.

```powershell
docker build -t jogo-adivinhacao .
docker run -d --name servidor-adivinhacao -p 5000:5000 jogo-adivinhacao
java Cliente
```

O cliente continua no Windows. O `-p 5000:5000` publica a porta do contêiner.

Para encerrar:

```powershell
docker stop servidor-adivinhacao
docker rm servidor-adivinhacao
```

## Protocolo

| Situação | Resposta do servidor |
| --- | --- |
| Palpite menor que o número | `MAIOR` |
| Palpite maior que o número | `MENOR` |
| Acerto | `ACERTOU` e, em seguida, o vencedor |
