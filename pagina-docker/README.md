# Página com Docker

Página HTML servida pelo Nginx dentro de um contêiner.

## Executar

Requisito: Docker Desktop em execução.

```powershell
docker compose up
```

Abra http://localhost:8080

Na configuração `8080:80`, o número 8080 é a porta do computador, usada no navegador. O número 80 é a porta do Nginx dentro do contêiner. O Docker liga as duas, e a página aparece em `localhost:8080`.

Para encerrar:

```powershell
docker compose down
```
