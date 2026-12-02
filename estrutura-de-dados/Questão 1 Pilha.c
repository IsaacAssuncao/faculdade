//Alunos : Adryan Gabriel Borges Rocha, Kauan Oliveira Dalat, Isaac Assunção 

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <math.h>

typedef struct No {
    int produto;
    float avaliacao;
    struct No *prox;
} No;

typedef struct {
    int numUsuarios;
    int numProdutos;
    No **linhas;
} Matriz;

char nomesProdutos[100][50];
int qtdProdutos = 0;

Matriz *CriarMatriz(int usuarios, int produtos);
void AdicionarProduto();
void RemoverProduto();
void AvaliarProduto(Matriz *m, int usuario, int produto, float nota);
float BuscarAvaliacao(Matriz *m, int usuario, int produto);
void RemoverAvaliacao(Matriz *m, int usuario, int produto);

Matriz *CriarMatriz(int usuarios, int produtos) {
    Matriz *m = (Matriz *) malloc(sizeof(Matriz));
    m->numUsuarios = usuarios;
    m->numProdutos = produtos;

    // aloca um array de ponteiros — cada posição representa um usuário
    // e vai apontar para a lista encadeada de avaliações dele
    m->linhas = (No **) malloc(sizeof(No *) * usuarios);

    // garante que nenhuma lista comece com lixo de memória
    for(int i = 0; i < usuarios; i++) {
        m->linhas[i] = NULL;
    }
    return m;
}

void AdicionarProduto() {
    if(qtdProdutos >= 100) {
        printf("\nLimite de produtos atingido.\n");
        return;
    }
    printf("Nome do produto: ");
    scanf(" %[^\n]", nomesProdutos[qtdProdutos]);
    qtdProdutos++;
    printf("\nProduto adicionado com sucesso!\n");
}

void RemoverProduto() {
    int indice;
    printf("Indice do produto: ");
    scanf("%d", &indice);
    if(indice < 0 || indice >= qtdProdutos) {
        printf("\nProduto invalido.\n");
        return;
    }

    // desloca todos os nomes uma posição para a esquerda
    // para preencher o buraco deixado pelo produto removido
    for(int i = indice; i < qtdProdutos - 1; i++) {
        strcpy(nomesProdutos[i], nomesProdutos[i + 1]);
    }
    qtdProdutos--;
    printf("\nProduto removido com sucesso!\n");
}

void AvaliarProduto(Matriz *m, int usuario, int produto, float nota) {
    if(usuario < 0 || usuario >= m->numUsuarios) {
        printf("\nUsuario invalido.\n");
        return;
    }

    // Bloqueia nota invalida
    if(nota < 1.0 || nota > 5.0) {
        printf("\nNota %.1f invalida. A nota deve ser entre 1.0 e 5.0.\n", nota);
        return;
    }
    // antes de inserir, verifica se o usuário já avaliou esse produto
    // se sim, só atualiza a nota — sem criar um nó novo
    No *atual = m->linhas[usuario];
    while(atual != NULL) {
        if(atual->produto == produto) {
            atual->avaliacao = nota;
            printf("\nAvaliacao atualizada com sucesso!\n");
            return;
        }
        atual = atual->prox;
    }

    // produto ainda não avaliado — cria um nó novo
    No *novo = (No *) malloc(sizeof(No));
    novo->produto = produto;
    novo->avaliacao = nota;
    novo->prox = NULL;

    // percorre a lista para achar a posição certa
    // a lista é mantida ordenada por índice de produto
    No *anterior = NULL;
    atual = m->linhas[usuario];
    while(atual != NULL && atual->produto < produto) {
        anterior = atual;
        atual = atual->prox;
    }

    // encadeia o novo nó no lugar certo
    if(anterior == NULL) {
        // inserção no início da lista
        novo->prox = m->linhas[usuario];
        m->linhas[usuario] = novo;
    }
    else {
        // inserção no meio ou no fim
        novo->prox = atual;
        anterior->prox = novo;
    }
    printf("\nProduto avaliado com sucesso!\n");
}

float BuscarAvaliacao(Matriz *m, int usuario, int produto) {
    if(usuario < 0 || usuario >= m->numUsuarios) {
        return 0.0;
    }
    No *atual = m->linhas[usuario];
    while(atual != NULL) {
        if(atual->produto == produto) {
            return atual->avaliacao;
        }
        atual = atual->prox;
    }
    // retorna 0.0 quando não há avaliação — também serve como sentinela
    // em outras funções para saber se o usuário avaliou ou não
    return 0.0;
}

void RemoverAvaliacao(Matriz *m, int usuario, int produto) {
    if(usuario < 0 || usuario >= m->numUsuarios) {
        printf("\nUsuario invalido.\n");
        return;
    }

    No *atual = m->linhas[usuario];
    No *anterior = NULL;

    // caminha pela lista guardando o nó anterior
    // para conseguir "pular" o nó que será removido
    while(atual != NULL && atual->produto != produto) {
        anterior = atual;
        atual = atual->prox;
    }

    if(atual == NULL) {
        printf("\nAvaliacao nao encontrada.\n");
        return;
    }

    // reconecta a lista ao redor do nó removido
    if(anterior == NULL) {
        // era o primeiro nó — atualiza a cabeça da lista
        m->linhas[usuario] = atual->prox;
    }
    else {
        // era um nó do meio ou fim — o anterior aponta para o próximo
        anterior->prox = atual->prox;
    }

    // libera a memória do nó removido
    free(atual);
    printf("\nAvaliacao removida com sucesso!\n");
}

void ListarAvaliacoes(Matriz *m, int usuario) {
    if(usuario < 0 || usuario >= m->numUsuarios) {
        printf("\nUsuario invalido.\n");
        return;
    }
    No *atual = m->linhas[usuario];
    if(atual == NULL) {
        printf("\nNenhuma avaliacao encontrada.\n");
        return;
    }
    printf("\n========== AVALIACOES DO USUARIO %d ==========\n", usuario);
    while(atual != NULL) {
        printf("Produto: %s | Nota: %.1f\n", nomesProdutos[atual->produto], atual->avaliacao);
        atual = atual->prox;
    }
}

float MediaProduto(Matriz *m, int produto) {
    float soma = 0.0;
    int quantidade = 0;

    // precisa varrer todos os usuários porque cada um
    // tem sua própria lista — não há índice direto por produto
    for(int i = 0; i < m->numUsuarios; i++) {
        No *atual = m->linhas[i];
        while(atual != NULL) {
            if(atual->produto == produto) {
                soma += atual->avaliacao;
                quantidade++;
            }
            atual = atual->prox;
        }
    }
    if(quantidade == 0) {
        return 0.0;
    }
    return soma / quantidade;
}

float SimilaridadeUsuarios(Matriz *m, int u1, int u2) {
    No *p1 = m->linhas[u1];
    No *p2 = m->linhas[u2];
    float produtoEscalar = 0.0;
    float norma1 = 0.0;
    float norma2 = 0.0;
    No *aux;

    // calcula a norma de cada usuário separadamente
    // (soma dos quadrados das notas)
    aux = m->linhas[u1];
    while(aux != NULL) {
        norma1 += aux->avaliacao * aux->avaliacao;
        aux = aux->prox;
    }
    aux = m->linhas[u2];
    while(aux != NULL) {
        norma2 += aux->avaliacao * aux->avaliacao;
        aux = aux->prox;
    }

    // aproveita que as listas são ordenadas por produto
    // para calcular o produto escalar em uma única passagem
    // avança o ponteiro do produto menor até encontrar um em comum
    while(p1 != NULL && p2 != NULL) {
        if(p1->produto == p2->produto) {
            produtoEscalar += p1->avaliacao * p2->avaliacao;
            p1 = p1->prox;
            p2 = p2->prox;
        }
        else if(p1->produto < p2->produto) {
            p1 = p1->prox;
        }
        else {
            p2 = p2->prox;
        }
    }

    // evita divisão por zero caso algum usuário não tenha avaliações
    // ou não haja nenhum produto em comum entre eles
    if(produtoEscalar == 0.0 || norma1 == 0.0 || norma2 == 0.0) {
        return 0.0;
    }
    return produtoEscalar / (sqrt(norma1) * sqrt(norma2));
}

void RecomendarProdutos(Matriz *m, int usuario, int k) {
    float medias[100];
    int produtos[100];
    int qtd = 0;

    // coleta apenas os produtos que o usuário ainda não avaliou
    for(int p = 0; p < qtdProdutos; p++) {
        if(BuscarAvaliacao(m, usuario, p) == 0.0) {
            medias[qtd] = MediaProduto(m, p);
            produtos[qtd] = p;
            qtd++;6
        }
    }

    // ordena por média decrescente usando bubble sort
    for(int i = 0; i < qtd - 1; i++) {
        for(int j = i + 1; j < qtd; j++) {
            if(medias[j] > medias[i]) {
                float tempMedia = medias[i];
                medias[i] = medias[j];
                medias[j] = tempMedia;
                int tempProduto = produtos[i];
                produtos[i] = produtos[j];
                produtos[j] = tempProduto;
            }
        }
    }
    printf("\n========== RECOMENDACOES ==========\n");
    if(qtd == 0) {
        printf("Nenhum produto para recomendar.\n");
        return;
    }

    // exibe no máximo k recomendações
    for(int i = 0; i < k && i < qtd; i++) {
        printf("%d - %s | Media: %.2f\n", produtos[i], nomesProdutos[produtos[i]], medias[i]);
    }
}

void ExibirMatriz(Matriz *m) {

    printf("\n========== MATRIZ COMPLETA ==========\n\n");

    printf("%12s", "");

    for(int p = 0; p < qtdProdutos; p++) {
        printf("P%-8d", p);
    }

    printf("\n");

    for(int u = 0; u < m->numUsuarios; u++) {

        printf("Usuario %-2d ", u);

        for(int p = 0; p < qtdProdutos; p++) {
            printf("%-9.1f", BuscarAvaliacao(m, u, p));
        }

        printf("\n");
    }

    printf("\n=== LEGENDA DOS PRODUTOS ===\n");

    for(int p = 0; p < qtdProdutos; p++) {
        printf("P%d = %s\n", p, nomesProdutos[p]);
    }
}

void LiberarMemoria(Matriz *m) {
    // percorre cada usuário e libera todos os nós da sua lista
    // é importante liberar os nós antes de liberar o array de ponteiros
    for(int i = 0; i < m->numUsuarios; i++) {
        No *atual = m->linhas[i];
        while(atual != NULL) {
            No *temp = atual;    // guarda referência antes de avançar
            atual = atual->prox; // avança primeiro, depois libera
            free(temp);          // libera o nó sem perder o fio da lista
        }
    }

    // agora que os nós foram liberados, libera o array de ponteiros
    free(m->linhas);

    // por fim libera a própria estrutura da matriz
    free(m);
    printf("\nMemoria liberada com sucesso.\n");
}

int main() {
    setlocale(LC_ALL, "");
    int usuarios;
    printf("Quantidade de usuarios: ");
    scanf("%d", &usuarios);
    Matriz *m = CriarMatriz(usuarios, 100);
    int opcao = -1;
    while(opcao != 0) {
        printf("\n====================================\n");
        printf(" SISTEMA DE RECOMENDACAO\n");
        printf("====================================\n");
        printf("1 - Adicionar Produto\n");
        printf("2 - Remover Produto\n");
        printf("3 - Avaliar Produto\n");
        printf("4 - Buscar Avaliacao\n");
        printf("5 - Remover Avaliacao\n");
        printf("6 - Listar Avaliacoes\n");
        printf("7 - Media de Produto\n");
        printf("8 - Similaridade Entre Usuarios\n");
        printf("9 - Recomendar Produtos\n");
        printf("10 - Exibir Matriz Completa\n");
        printf("0 - Sair\n");
        printf("\nOpcao: ");
        scanf("%d", &opcao);
        int usuario;
        int produto;
        float nota;
        switch(opcao) {
            case 1:
                AdicionarProduto();
                break;
            case 2:
                RemoverProduto();
                break;
            case 3:
                printf("Usuario: ");
                scanf("%d", &usuario);
                printf("\n=== PRODUTOS ===\n");
                for(int i = 0; i < qtdProdutos; i++) {
                    printf("%d - %s\n", i, nomesProdutos[i]);
                }
                printf("Produto: ");
                scanf("%d", &produto);
                if(produto < 0 || produto >= qtdProdutos) {
                    printf("\nID de produto invalido.\n");
                    break;
                }
                printf("Nota (1.0 a 5.0): ");
                scanf("%f", &nota);
                AvaliarProduto(m, usuario, produto, nota);
                break;
            case 4:
                printf("Usuario: ");
                scanf("%d", &usuario);

                printf("Produto: ");
                scanf("%d", &produto);

                nota = BuscarAvaliacao(m, usuario, produto);

                if(nota == 0.0) {
                    printf("\nAvaliacao nao encontrada.\n");
                }
                else {
                    printf("\nNota encontrada: %.1f\n", nota);
    }
                break;
            case 5:
                printf("Usuario: ");
                scanf("%d", &usuario);
                printf("Produto: ");
                scanf("%d", &produto);
                RemoverAvaliacao(m, usuario, produto);
                break;
            case 6:
                printf("Usuario: ");
                scanf("%d", &usuario);
                ListarAvaliacoes(m, usuario);
                break;
            case 7:
                printf("Produto: ");
                scanf("%d", &produto);
                printf("\nMedia do produto: %.2f\n", MediaProduto(m, produto));
                break;
            case 8: {
                int u1;
                int u2;
                printf("Usuario 1: ");
                scanf("%d", &u1);
                printf("Usuario 2: ");
                scanf("%d", &u2);
                printf("\nSimilaridade: %.4f\n", SimilaridadeUsuarios(m, u1, u2));
                break;
            }
            case 9: {
                int k;
                printf("Usuario: ");
                scanf("%d", &usuario);
                printf("Quantidade de recomendacoes: ");
                scanf("%d", &k);
                RecomendarProdutos(m, usuario, k);
                break;
            }
            case 10:
                ExibirMatriz(m);
                break;
            case 0:
                LiberarMemoria(m);
                printf("\nEncerrando sistema...\n");
                break;
            default:
                printf("\nOpcao invalida.\n");
        }
    }
    return 0;
}