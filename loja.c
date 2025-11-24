#include <stdio.h>
#include <stdlib.h>
#include "loja.h"

Node* criarNo(Produto p) {
    Node *n;
    n = (Node*) malloc(sizeof(Node));
    if (n == NULL) {
        printf("\nErro ao alocar memória.\n");
        return NULL;
    }
    n->p = p;
    n->next = NULL;
    return n;
}

Node* buscarPorCodigo(Node *head, int codigo) {
    while (head != NULL) {
        if (head->p.codigo == codigo)
            return head;
        head = head->next;
    }
    return NULL;
}

Node* cadastrarProduto(Node *head) {
    Produto p;
    printf("\nCodigo do produto: ");
    scanf("%d", &p.codigo);

    if (buscarPorCodigo(head, p.codigo) != NULL) {
        printf("\nO codigo ja existe.\n");
        return head;
    }

    printf("Nome do produto (sem espacos): ");
    scanf("%s", p.nome);

    printf("Valor de compra: ");
    scanf("%f", &p.compra);

    printf("Valor de venda: ");
    scanf("%f", &p.venda);

    printf("Quantidade em estoque: ");
    scanf("%d", &p.quantidade);

    Node *n = criarNo(p);
    if (n == NULL) {
        printf("\nErro ao alocar memoria.\n");
        return head;
    }

    n->next = head;   
    head = n;         

    printf("\nProduto cadastrado!\n");
    return head;      
}

void atualizarProduto(Node *head) {
    int codigo;
    printf("\nCodigo do produto: ");
    scanf("%d", &codigo);

    Node *n = buscarPorCodigo(head, codigo);
    if (n == NULL) {
        printf("\nProduto nao encontrado.\n");
        return;
    }

    printf("Novo valor de compra: ");
    scanf("%f", &n->p.compra);

    printf("Novo valor de venda: ");
    scanf("%f", &n->p.venda);

    printf("Nova quantidade em estoque: ");
    scanf("%d", &n->p.quantidade);

    printf("\nProduto atualizado!\n");
}

Node* excluirProduto(Node *head) {
    int codigo;
    printf("\nCodigo do produto: ");
    scanf("%d", &codigo);

    Node *aux = head;
    Node *prev = NULL;

    while (aux != NULL) {
        if (aux->p.codigo == codigo) {
            if (prev == NULL) {
                head = aux->next;  
            } else {
                prev->next = aux->next;
            }
            free(aux);
            printf("\nProduto excluido!\n");
            return head;
        }
        prev = aux;
        aux = aux->next;
    }

    printf("\nProduto nao encontrado.\n");
    return head;
}

void qtdVendida(Node *head) {
    int codigo, qtd;
    printf("\nCodigo do produto: ");
    scanf("%d", &codigo);

    Node *n = buscarPorCodigo(head, codigo);
    if (n == NULL) {
        printf("\nProduto nao encontrado.\n");
        return;
    }

    printf("Quantidade comprada: ");
    scanf("%d", &qtd);

    if (qtd > n->p.quantidade) {
        printf("\nEstoque insuficiente!\n");
        return;
    }

    n->p.quantidade -= qtd;
    float total = qtd * n->p.venda;

    printf("\n\nVenda realizada!\n");
    printf("Produto: %s\n", n->p.nome);
    printf("Quantidade: %d\n", qtd);
    printf("Total: R$ %.2f\n", total);
}

void listarProdutos(Node *head) {
    if (head == NULL) {
        printf("\nNenhum produto cadastrado.\n");
        return;
    }

    printf("\n------------------------- LISTA DE PRODUTOS -------------------------\n");

    while (head != NULL) {
        printf("\nCodigo: %d | Nome: %s | Compra: R$ %.2f | Venda: R$ %.2f | Estoque: %d\n",
               head->p.codigo, head->p.nome, head->p.compra,
               head->p.venda, head->p.quantidade);
        head = head->next;
    }
}

Node* freeAll(Node *head) {
    Node *aux = head;
    while (aux != NULL) {
        Node *tmp = aux;
        aux = aux->next;
        free(tmp);
    }
    return NULL;
}

int main() {
    Node *head = NULL;
    int op;

    do {
        printf("\n ------------------------------- MENU ------------------------------- \n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Atualizar produto\n");
        printf("3 - Excluir produto\n");
        printf("4 - Produto vendido\n");
        printf("5 - Listar produtos\n");
        printf("6 - Sair\n");
        printf("\nOpcao: ");
        scanf("%d", &op);

        switch (op) {
            case 1: head = cadastrarProduto(head); 
                break;
            case 2: atualizarProduto(head); 
                break;
            case 3: head = excluirProduto(head); 
                break;
            case 4: qtdVendida(head); 
                break;
            case 5: listarProdutos(head); 
                break;
            case 6: printf("\n ------------------------- Memoria liberada! ------------------------- \n"); 
                break;
            default: printf("\nOpcao invalida.\n");
        }

    } while (op != 6);

    head = freeAll(head);
    return 0;
}
