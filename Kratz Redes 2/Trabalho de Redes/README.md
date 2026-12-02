# Jogo de adivinhação TCP no Docker — Redes de Computadores II

Avaliação prática N2. O servidor Java do jogo de adivinhação roda dentro de um contêiner Docker. O cliente roda no Windows, fora do contêiner, e conversa com o servidor pela porta TCP **5000**.

## Integrantes do grupo

| Nome completo |
| ------------- |
| Adryan Gabriel Borges Rocha |
| Arthur Barros de Queiroz |
| Isaac Assunção Almeida |
| Kauan Dalat |
| Maria Luísa Leite Silveira |

## O que tem nesta pasta

| Arquivo | Função |
| ------- | ------ |
| `Servidor.java` | Servidor do jogo (socket TCP na porta 5000, um número de 0 a 1000) |
| `Cliente.java` | Cliente do jogo, executado fora do contêiner |
| `Dockerfile` | Receita da imagem: base Java, cópia, compilação, porta e início do servidor |
| `README.md` | Comandos usados para construir a imagem e executar o contêiner |

O jogo não foi reescrito. O `Dockerfile` apenas embala o projeto que o grupo já tinha.

## Antes de começar

1. Abra o **Docker Desktop** e espere o status ficar *Running* (o motor Linux precisa estar no ar).
2. Confira o Java no PowerShell: `java -version` e `javac -version`.
3. Abra o PowerShell **nesta pasta** (a pasta em que estão o `Dockerfile` e os `.java`).

```powershell
cd "C:\Users\Tatiane\OneDrive\Desktop\Trabalho de Redes"
```

## 1. Construir a imagem

O nome `jogo-adivinhacao-grupo` identifica o jogo e o grupo. O ponto final é a pasta atual, de onde o Docker lê o `Dockerfile`.

```powershell
docker build -t jogo-adivinhacao-grupo .
```

Na primeira vez o Docker baixa a imagem `eclipse-temurin:17-jdk`. Isso exige internet e pode demorar.

Confira se a imagem foi criada:

```powershell
docker images jogo-adivinhacao-grupo
```

## 2. Executar o servidor no contêiner

O `-d` deixa o servidor rodando em segundo plano, então o PowerShell continua livre. O `-p 5000:5000` publica a porta do contêiner na porta 5000 do Windows. Sem isso o cliente de fora não alcança o servidor.

```powershell
docker run -d --name servidor-adivinhacao -p 5000:5000 jogo-adivinhacao-grupo
```

Confira se o contêiner está em execução e se o servidor subiu:

```powershell
docker ps
docker logs servidor-adivinhacao
```

`docker ps` só lista contêineres que estão rodando. Se o servidor tiver sido interrompido, a lista fica vazia e o cliente recebe `Connection refused`. Nesse caso, suba de novo com `docker start servidor-adivinhacao`.

A saída esperada do log é:

```text
Servidor na porta 5000
```

## 3. Compilar e executar o cliente (fora do contêiner)

Em um **segundo** PowerShell, na mesma pasta:

```powershell
cd "C:\Users\Tatiane\OneDrive\Desktop\Trabalho de Redes"
javac Cliente.java
java Cliente localhost
```

`localhost` funciona porque a porta 5000 do contêiner foi publicada no Windows. O cliente mostra:

```text
Digite um número de 0 a 1000 ou SAIR.
[servidor] BEM_VINDO Digite um número entre 0 e 1000
```

No terminal do contêiner aparece uma linha `Conectou: ...`. O IP costuma ser o da rede interna do Docker (por exemplo `192.168.65.1`), porque o cliente está fora do contêiner. Isso é o esperado.

## 4. Jogar até acertar

Digite um número e pressione Enter.

| Palpite | Resposta | Significado |
| ------- | -------- | ----------- |
| menor que o secreto | `[servidor] MAIOR` | o número secreto é maior |
| maior que o secreto | `[servidor] MENOR` | o número secreto é menor |
| texto ou fora de 0 a 1000 | `[servidor] ERRO ...` | palpite inválido; o jogo continua |
| o número secreto | `[servidor] ACERTOU` e depois `VENCEDOR ...` | fim da partida |

Para achar o número com poucos palpites, use busca binária: comece em `500`. Se a resposta for `MAIOR`, chute o meio da metade de cima; se for `MENOR`, o meio da metade de baixo. Repita até receber `ACERTOU`.

O anúncio final tem o formato:

```text
[servidor] VENCEDOR IP=... HOST=... NUMERO=... PORTA=...
```

`NUMERO` é o valor que o servidor sorteou. O cliente encerra sozinho depois desse anúncio.

## 5. Parar e repetir (demonstração para o professor)

Para encerrar o servidor:

```powershell
docker stop servidor-adivinhacao
```

Se for criar o contêiner de novo com o mesmo nome, apague o anterior antes:

```powershell
docker rm servidor-adivinhacao
```

Para reconstruir a imagem e subir de novo, na pasta do projeto:

```powershell
docker build -t jogo-adivinhacao-grupo .
docker run -d --name servidor-adivinhacao -p 5000:5000 jogo-adivinhacao-grupo
```

Cada `docker run` sorteia um número novo. O cliente precisa ser aberto de novo com `java Cliente localhost`.

## O que cada comando Docker faz

| Comando | Para que serve |
| ------- | -------------- |
| `docker build -t jogo-adivinhacao-grupo .` | Lê o `Dockerfile`, compila o Java dentro da imagem e grava a imagem com esse nome |
| `docker images` | Lista as imagens que existem na máquina, inclusive a que acabou de ser criada |
| `docker run -d --name servidor-adivinhacao -p 5000:5000 jogo-adivinhacao-grupo` | Cria o contêiner em segundo plano, publica a porta 5000 e inicia o `java Servidor` |
| `docker ps` | Mostra os contêineres em execução |
| `docker logs servidor-adivinhacao` | Mostra o que o servidor imprimiu (útil se ele tiver sido iniciado em segundo plano) |
| `docker stop servidor-adivinhacao` | Pede ao contêiner para parar |
| `docker rm servidor-adivinhacao` | Apaga o contêiner parado, para poder criar outro com o mesmo nome |

## Capturas pedidas na entrega

1. `docker images`, com `jogo-adivinhacao-grupo` visível.
2. O contêiner em execução: terminal com `Servidor na porta 5000` e, se possível, `docker ps`.
3. O cliente jogando: conexão (`BEM_VINDO`), palpites (`MAIOR` ou `MENOR`) e o fim (`ACERTOU` e `VENCEDOR`).
