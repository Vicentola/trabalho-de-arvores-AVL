#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Node {
    int id; // chave de ordenação arvore 
    char nome[100];
    long tamanho; 
    struct Node *esq;
    struct Node *dir;
    int altura;
} Node;

// func auxiliar para encontrar o maximo entre 2 nums
int maximo(int a, int b) {
    
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

int altura(Node *n) { // no folha, h max
    if (n == NULL)
        return 0;
    return n->altura;
}

int fatorBalanceamento(Node *n) {                   // calcuulo fator de balaencemanto
    if (n == NULL)
        return 0;
    return altura(n->esq) - altura(n->dir);
}

Node* criarNo(int id, char *nome, long tamanho) {  
                //casting converte void pra node
    Node *novo = (Node*)malloc(sizeof(Node));         // alocacao de memoria
    novo->id = id;
    // tinha usado strcpy mas deu overflow
    strncpy(novo->nome, nome, sizeof(novo->nome) - 1); // -1 vai reservar espaço para o \0 copia str e o num de caracteres
    novo->nome[sizeof(novo->nome) - 1] = '\0';
    novo->tamanho = tamanho; 
    novo->esq = NULL;
    novo->dir = NULL;
    novo->altura = 1;
    return novo;
}

Node* rotacaoDireita(Node *y) {
    Node *x = y->esq; // x filho E de y
    Node *sb = x->dir;                 // sb filho D de x             


    x->dir = y;   // x vira a nova raiz 
    y->esq = sb; // sb vira filho E de y
                                                    // 1 representa o no atual
    y->altura = maximo(altura(y->esq), altura(y->dir)) + 1;
    x->altura = maximo(altura(x->esq), altura(x->dir)) + 1;

    return x; 
}

Node* rotacaoEsquerda(Node *x) {
    Node *y = x->dir;
    Node *sb = y->esq;

    y->esq = x;
    x->dir = sb;

    x->altura = maximo(altura(x->esq), altura(x->dir)) + 1;
    y->altura = maximo(altura(y->esq), altura(y->dir)) + 1;

    return y;
}

Node* inserir(Node *raiz, int id, char *nome, long tamanho) {  
    if (raiz == NULL)
        return criarNo(id, nome, tamanho);  

    if (id < raiz->id)
        raiz->esq = inserir(raiz->esq, id, nome, tamanho); // filho menor direita
    else if (id > raiz->id)
        raiz->dir = inserir(raiz->dir, id, nome, tamanho); // filho maior esquerda
    else
        return raiz; // n pode id duplicado

    raiz->altura = 1 + maximo(altura(raiz->esq), altura(raiz->dir));

    int fator_balanceamento = fatorBalanceamento(raiz);

    // caso EE
    if (fator_balanceamento > 1 && id < raiz->esq->id)
        return rotacaoDireita(raiz);

    // caso DD
    if (fator_balanceamento < -1 && id > raiz->dir->id)                                                 //onde ocorrem as 4 rotations
        return rotacaoEsquerda(raiz);

    //caso ED
    if (fator_balanceamento > 1 && id > raiz->esq->id) {
        raiz->esq = rotacaoEsquerda(raiz->esq);
        return rotacaoDireita(raiz);
    }

    // caso DE
    if (fator_balanceamento < -1 && id < raiz->dir->id) {
        raiz->dir = rotacaoDireita(raiz->dir);
        return rotacaoEsquerda(raiz);
    }

    return raiz;
}

Node* valorMinimoNo(Node *no) {  //encontra o nó com menor id 
    Node *atual = no;
    while (atual->esq != NULL)                         
        atual = atual->esq;
    return atual;
}

Node* remover(Node *raiz, int id) {
    if (raiz == NULL)
        return raiz;

    if (id < raiz->id)
        raiz->esq = remover(raiz->esq, id);
    else if (id > raiz->id)                           //condiçao recursiva,navega pela arvoré até achar o id do nó a ser removido
        raiz->dir = remover(raiz->dir, id);
    else {
        // no com 1 ou nenhum filho
        if ((raiz->esq == NULL) || (raiz->dir == NULL)) {
           Node *temp;   // ponteiro temporario pra guardar o filho e copia os dados do filho para a raiz
        if (raiz->esq != NULL) {
         temp = raiz->esq;
        } 
        else {
            temp = raiz->dir;
            }

            // caso sem filhos
            if (temp == NULL) {
                temp = raiz;
                raiz = NULL;
            } else // caso com um filho
                *raiz = *temp; 
            
            free(temp); // libera memória
        } else {
            // no com 2 filhos pega o sucessor em ordem 
            Node *temp = valorMinimoNo(raiz->dir);
            raiz->id = temp->id;
            strcpy(raiz->nome, temp->nome);                                                 // usei em ordem pois sempre retorna os valores ordenados
            raiz->tamanho = temp->tamanho; 
            raiz->dir = remover(raiz->dir, temp->id);
        }
    }

    // se a arvore tinha apenas 1 nó
    if (raiz == NULL)
        return raiz;

    raiz->altura = 1 + maximo(altura(raiz->esq), altura(raiz->dir));

    int fator_balanceamento = fatorBalanceamento(raiz);

    // casos  balanceamento após a remoção
    if (fator_balanceamento > 1 && fatorBalanceamento(raiz->esq) >= 0)
        return rotacaoDireita(raiz);

    if (fator_balanceamento > 1 && fatorBalanceamento(raiz->esq) < 0) {
        raiz->esq = rotacaoEsquerda(raiz->esq);                               //ve o fator de balanceamento após a remoção 
                                                                                // e rebalanceia
        return rotacaoDireita(raiz);
    }

    if (fator_balanceamento < -1 && fatorBalanceamento(raiz->dir) <= 0)
        return rotacaoEsquerda(raiz);

    if (fator_balanceamento < -1 && fatorBalanceamento(raiz->dir) > 0) {
        raiz->dir = rotacaoDireita(raiz->dir);
        return rotacaoEsquerda(raiz);
    }

    return raiz;
}

Node* buscar(Node *raiz, int id) {
    if (raiz == NULL || raiz->id == id)
        return raiz;
                                                        // algoritimo busca
    if (raiz->id < id)
        return buscar(raiz->dir, id);

    return buscar(raiz->esq, id);
}

void emOrdem(Node *raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esq);
        printf("ID: %d, Nome: %s, Tamanho: %ld bytes\n", raiz->id, raiz->nome, raiz->tamanho);  
        emOrdem(raiz->dir);
    }
}

void liberarArvore(Node *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esq);                         //libera memória da arvore pra n ter leak de memória
        liberarArvore(raiz->dir);
        free(raiz);
    }
}

int main() {
    Node *raiz = NULL;
    int opcao, id;
    char nome[100];
    long tamanho; 

    do {
        printf("\n=== Gerenciamento de Arquivos Lónguitéchi ===\n");
        printf("1. Armazenar arquivo\n");
        printf("2. Buscar arquivo\n");
        printf("3. Remover arquivo\n");
        printf("4. Mostrar toda a arvore\n");
        printf("5. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite o ID do arquivo: ");
                scanf("%d", &id);
                printf("Digite o nome do arquivo: ");
                scanf("%s", nome);
                printf("Digite o tamanho do arquivo (bytes): ");  
                scanf("%ld", &tamanho);
                raiz = inserir(raiz, id, nome, tamanho);  
                printf("Arquivo armazenado com sucesso!\n");
                break;
            case 2:
                printf("Digite o ID a ser buscado: ");
                scanf("%d", &id);
                Node *resultado = buscar(raiz, id);
                if (resultado != NULL)
                    printf("Arquivo encontrado: ID: %d, Nome: %s, Tamanho: %ld bytes\n", resultado->id, resultado->nome, resultado->tamanho);  
                else
                    printf("Arquivo nao encontrado.\n");
                break;
            case 3:
                printf("Digite o ID a ser removido: ");
                scanf("%d", &id);
                raiz = remover(raiz, id);
                printf("Arquivo removido com sucesso!\n");
                break;
            case 4:
                printf("Arquivos armazenados (em ordem):\n");
                if (raiz == NULL)
                    printf("A arvore esta vazia.\n");
                else
                    emOrdem(raiz);
                break;
            case 5:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 5);

    liberarArvore(raiz);
    return 0;
}