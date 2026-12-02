# Jogo de Adivinhação (TCP) — Avaliação Prática N2
# Grupo: Adryan Gabriel Borges Rocha, Arthur Barros de Queiroz,
#        Isaac Assunção Almeida, Kauan Dalat, Maria Luísa Leite Silveira

# Imagem base com JDK 17, compatível com o projeto (requer Java 11 ou superior).
FROM eclipse-temurin:17-jdk

# Diretório de trabalho dentro do contêiner.
WORKDIR /app

# Copia os fontes necessários para compilar a aplicação.
COPY Servidor.java Cliente.java ./

# Compila o servidor e o cliente.
# Gera Servidor.class, Servidor$Jogador.class e Cliente.class.
RUN javac Servidor.java Cliente.java

# Porta TCP em que o servidor do jogo escuta.
EXPOSE 5000

# Sobe o servidor automaticamente quando o contêiner inicia.
CMD ["java", "Servidor"]
