typedef struct tproduto {
    int codigo;
    char nome[50];
    float compra;
    float venda;
    int quantidade;
} Produto;

typedef struct tnode {
    Produto p;
    struct tnode *next;
} Node;

Node* criarNo(Produto p);
Node* buscarPorCodigo(Node *head, int codigo);
Node* cadastrarProduto(Node *head);
void atualizarProduto(Node *head);
Node* excluirProduto(Node *head);
void qtdVendida(Node *head);
void listarProdutos(Node *head);
Node* freeAll(Node *head);
