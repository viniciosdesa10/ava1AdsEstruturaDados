#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- 1. Definição da Estrutura (Nó) ---
typedef struct No {
    char nome[50];
    int quantidade;
    struct No *proximo;
} No;

// --- 2. Definição da Estrutura (Lista) ---
typedef struct {
    No *cabeca;
} ListaEncadeada;

// --- Protótipos das Funções ---
void inicializarLista(ListaEncadeada *lista);
void incluir(ListaEncadeada *lista, const char *nome, int quantidade);
void consultarEstoque(ListaEncadeada *lista);
No *consultarItem(ListaEncadeada *lista, const char *nome);
void alterar(ListaEncadeada *lista, const char *nome, int nova_quantidade);
void remover(ListaEncadeada *lista, const char *nome);
void menu();

// ---------------------------------------------
//                IMPLEMENTAÇÃO
// ---------------------------------------------

void inicializarLista(ListaEncadeada *lista) {
    lista->cabeca = NULL;
}

// --- Operação 1: Inclusão ---
void incluir(ListaEncadeada *lista, const char *nome, int quantidade) {
    // 1. Aloca memória para o novo nó
    No *novo_no = (No *)malloc(sizeof(No));
    if (novo_no == NULL) {
        printf("\nErro de alocação de memória!\n");
        return;
    }

    // 2. Preenche os dados do novo nó
    strcpy(novo_no->nome, nome);
    novo_no->quantidade = quantidade;
    novo_no->proximo = NULL;

    // 3. Insere na lista
    if (lista->cabeca == NULL) {
        // Se a lista está vazia, o novo nó é a cabeça
        lista->cabeca = novo_no;
    } else {
        // Percorre a lista até o último nó
        No *atual = lista->cabeca;
        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }
        // O último nó aponta para o novo nó
        atual->proximo = novo_no;
    }
    printf("\nVerdura '%s' adicionada ao estoque.\n", nome);
}

// --- Operação 2a: Consultar Estoque Completo ---
void consultarEstoque(ListaEncadeada *lista) {
    if (lista->cabeca == NULL) {
        printf("\nO estoque está vazio.\n");
        return;
    }

    printf("\n--- Estoque Atual de Verduras ---\n");
    No *atual = lista->cabeca;
    while (atual != NULL) {
        printf("- %s: %d unidades\n", atual->nome, atual->quantidade);
        atual = atual->proximo;
    }
    printf("----------------------------------\n");
}

// --- Operação 2b: Consultar Item Específico ---
No *consultarItem(ListaEncadeada *lista, const char *nome) {
    No *atual = lista->cabeca;
    while (atual != NULL) {
        // Compara ignorando case-sensitivity (opcional, mas útil)
        if (strcasecmp(atual->nome, nome) == 0) { 
            return atual; // Retorna o nó encontrado
        }
        atual = atual->proximo;
    }
    return NULL; // Retorna NULL se não encontrar
}

// --- Operação 3: Alteração ---
void alterar(ListaEncadeada *lista, const char *nome, int nova_quantidade) {
    No *no_verdura = consultarItem(lista, nome);
    
    if (no_verdura != NULL) {
        no_verdura->quantidade = nova_quantidade;
        printf("\nQuantidade de '%s' atualizada para %d unidades.\n", nome, nova_quantidade);
    } else {
        printf("\nErro: Verdura '%s' não encontrada no estoque para alteração.\n", nome);
    }
}

// --- Operação 4: Remoção ---
void remover(ListaEncadeada *lista, const char *nome) {
    No *atual = lista->cabeca;
    No *anterior = NULL;

    // 1. Busca pelo nó a ser removido
    while (atual != NULL && strcasecmp(atual->nome, nome) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        // Nó não encontrado
        printf("\nErro: Verdura '%s' não encontrada no estoque para remoção.\n", nome);
        return;
    }

    // 2. Remoção efetiva
    if (anterior == NULL) {
        // O nó a ser removido é a cabeça
        lista->cabeca = atual->proximo;
    } else {
        // O nó a ser removido está no meio ou fim
        anterior->proximo = atual->proximo;
    }
    
    // Libera a memória do nó removido
    free(atual);
    printf("\nVerdura '%s' removida com sucesso do estoque.\n", nome);
}


// ---------------------------------------------
//                  MENU E MAIN
// ---------------------------------------------

void menu() {
    printf("\n\n--- Menu de Gerenciamento de Estoque ---\n");
    printf("1. Incluir nova verdura\n");
    printf("2. Consultar estoque completo\n");
    printf("3. Consultar verdura especifica\n");
    printf("4. Alterar quantidade de verdura\n");
    printf("5. Remover verdura do estoque\n");
    printf("6. Sair\n");
    printf("Escolha uma opcao: ");
}

int main() {
    ListaEncadeada estoque;
    inicializarLista(&estoque);
    int opcao, quantidade;
    char nome[50];

    // Inclusões iniciais para demonstração
    incluir(&estoque, "Alface", 50);
    incluir(&estoque, "Tomate", 120);
    
    while (1) {
        menu();
        if (scanf("%d", &opcao) != 1) {
            // Limpa o buffer em caso de entrada não numérica
            while (getchar() != '\n');
            printf("\nOpcao invalida. Por favor, digite um numero.\n");
            continue;
        }
        
        // Limpa o buffer do teclado após a leitura do número
        while (getchar() != '\n'); 

        if (opcao == 6) {
            printf("\nEncerrando o programa de controle de estoque. Ate mais!\n");
            break;
        }

        switch (opcao) {
            case 1:
                printf("Nome da verdura a incluir: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = 0; // Remove o newline
                
                printf("Quantidade inicial: ");
                if (scanf("%d", &quantidade) == 1 && quantidade >= 0) {
                    incluir(&estoque, nome, quantidade);
                } else {
                    printf("Quantidade invalida. Deve ser um numero nao negativo.\n");
                    // Limpa o buffer em caso de erro no scanf
                    while (getchar() != '\n'); 
                }
                break;

            case 2:
                consultarEstoque(&estoque);
                break;

            case 3:
                printf("Nome da verdura a consultar: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = 0; // Remove o newline
                
                No *item = consultarItem(&estoque, nome);
                if (item != NULL) {
                    printf("\nItem Encontrado: **%s** - %d unidades.\n", item->nome, item->quantidade);
                } else {
                    printf("\nVerdura '%s' nao encontrada no estoque.\n", nome);
                }
                break;

            case 4:
                printf("Nome da verdura para alterar a quantidade: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = 0; // Remove o newline
                
                printf("Nova quantidade: ");
                if (scanf("%d", &quantidade) == 1 && quantidade >= 0) {
                    alterar(&estoque, nome, quantidade);
                } else {
                    printf("Quantidade invalida. Deve ser um numero nao negativo.\n");
                    while (getchar() != '\n'); 
                }
                break;

            case 5:
                printf("Nome da verdura para remover: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = 0; // Remove o newline
                remover(&estoque, nome);
                break;

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }
    }
    
    // Liberação de memória: Importante para evitar memory leaks
    No *atual = estoque.cabeca;
    No *proximo;
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    return 0;
}