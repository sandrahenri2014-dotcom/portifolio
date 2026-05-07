#include <stdio.h>

#define MAX_PRODUTOS 100
#define MAX_VENDAS 100

// Struct solicitada para o Produto
struct Produto {
    int codigo;
    char nome[50];
    float valorUnitario;
    int estoque;
};

// Struct adicional para guardar as vendas e poder listar depois
struct Venda {
    int codigoProduto;
    int quantidade;
    float valorTotal;
};

// Funcao para cadastrar um produto
void cadastrarProduto(struct Produto produtos[], int *qtdProdutos) {
    if (*qtdProdutos >= MAX_PRODUTOS) {
        printf("erro: limite maximo de produtos atingido!\n");
        return;
    }

    struct Produto novo;
    
    printf("\n--- cadastrar produto ---\n");
    
    printf("codigo do produto: ");
    scanf("%d", &novo.codigo);
    
    printf("nome do produto: ");
    // O espaco no inicio do scanf (" %[^\n]") ajuda a ignorar o 'Enter' da leitura anterior
    // e permite ler nomes com espacos usando apenas o scanf simples
    scanf(" %[^\n]", novo.nome); 

    // Validacao do valor unitario usando do-while
    do {
        printf("valor unitario: ");
        scanf("%f", &novo.valorUnitario);
        
        if (novo.valorUnitario <= 0) {
            printf("erro: o valor unitario deve ser maior que zero.\n");
        }
    } while (novo.valorUnitario <= 0);

    // Validacao do estoque inicial usando while (apenas para variar as estruturas de repeticao)
    printf("quantidade em estoque: ");
    scanf("%d", &novo.estoque);
    while (novo.estoque < 0) {
        printf("erro: o estoque nao pode ser negativo.\n");
        printf("quantidade em estoque: ");
        scanf("%d", &novo.estoque);
    }

    // Salva o produto no vetor e aumenta a quantidade
    produtos[*qtdProdutos] = novo;
    (*qtdProdutos)++;
    
    printf("produto cadastrado com sucesso!\n");
}

// Funcao para listar todos os produtos
void listarProdutos(struct Produto produtos[], int qtdProdutos) {
    printf("\n--- lista de produtos ---\n");
    
    if (qtdProdutos == 0) {
        printf("nenhum produto cadastrado no momento.\n");
        return;
    }
    
    // Lista os produtos usando for
    for (int i = 0; i < qtdProdutos; i++) {
        printf("codigo: %d | nome: %s | valor: r$ %.2f | estoque: %d\n", 
            produtos[i].codigo, produtos[i].nome, produtos[i].valorUnitario, produtos[i].estoque);
    }
}

// Funcao para vender um produto
void venderProduto(struct Produto produtos[], int qtdProdutos, struct Venda vendas[], int *qtdVendas) {
    int codigoBusca, qtdDesejada;
    int indice = -1; // -1 significa que ainda nao encontrou o produto

    printf("\n--- vender produto ---\n");
    printf("informe o codigo do produto: ");
    scanf("%d", &codigoBusca);

    // Buscar o produto no vetor (usando for e if)
    for (int i = 0; i < qtdProdutos; i++) {
        if (produtos[i].codigo == codigoBusca) {
            indice = i;
            break; // Achou o produto, pode parar de procurar
        }
    }

    // Se continuar -1, o produto nao existe
    if (indice == -1) {
        printf("erro: produto com codigo %d nao encontrado.\n", codigoBusca);
        return; 
    }
    
    printf("produto encontrado: %s | estoque disponivel: %d\n", produtos[indice].nome, produtos[indice].estoque);
    printf("informe a quantidade vendida: ");
    scanf("%d", &qtdDesejada);

    // Validacoes da venda usando if / else
    if (qtdDesejada <= 0) {
        printf("a quantidade vendida deve ser maior que zero.\n");
    } else if (produtos[indice].estoque - qtdDesejada < 0) {
        printf("estoque insuficiente. esta venda deixaria o estoque negativo.\n");
    } else {
        // Realizar a baixa no estoque
        produtos[indice].estoque -= qtdDesejada;
        
        // Calcular o valor total
        float valorTotal = qtdDesejada * produtos[indice].valorUnitario;
        
        // Salvar a venda no vetor de vendas
        vendas[*qtdVendas].codigoProduto = codigoBusca;
        vendas[*qtdVendas].quantidade = qtdDesejada;
        vendas[*qtdVendas].valorTotal = valorTotal;
        (*qtdVendas)++; // Aumenta a quantidade de vendas registradas
        
        printf("venda realizada com sucesso! valor total da venda: r$ %.2f\n", valorTotal);
    }
}

// Funcao para listar as vendas realizadas
void listarVendas(struct Venda vendas[], int qtdVendas) {
    printf("\n--- lista de vendas ---\n");
    
    if (qtdVendas == 0) {
        printf("nenhuma venda realizada ainda.\n");
        return;
    }
    
    float totalArrecadado = 0;
    
    for (int i = 0; i < qtdVendas; i++) {
        printf("venda %d -> codigo produto: %d | quantidade: %d | valor total: r$ %.2f\n", 
            i + 1, vendas[i].codigoProduto, vendas[i].quantidade, vendas[i].valorTotal);
        
        totalArrecadado += vendas[i].valorTotal;
    }
    
    printf("------------------------------------\n");
    printf("total arrecadado no geral: r$ %.2f\n", totalArrecadado);
}

int main() {
    // Vetores para guardar as informacoes
    struct Produto produtos[MAX_PRODUTOS];
    struct Venda vendas[MAX_VENDAS];
    
    int qtdProdutos = 0; // Controla quantos produtos ja foram cadastrados
    int qtdVendas = 0;   // Controla quantas vendas ja foram feitas
    int opcao;

    // Menu principal com do-while
    do {
        printf("\n===== menu =====\n");
        printf("1 - cadastrar produto\n");
        printf("2 - listar produtos\n");
        printf("3 - vender produto\n");
        printf("4 - listar vendas\n");
        printf("5 - sair\n");
        printf("escolha uma opcao: ");
        scanf("%d", &opcao);

        // switch para lidar com as opcoes do menu
        switch (opcao) {
            case 1:
                cadastrarProduto(produtos, &qtdProdutos);
                break;
            case 2:
                listarProdutos(produtos, qtdProdutos);
                break;
            case 3:
                venderProduto(produtos, qtdProdutos, vendas, &qtdVendas);
                break;
            case 4:
                listarVendas(vendas, qtdVendas);
                break;
            case 5:
                printf("encerrando o programa... ate mais!\n");
                break;
            default:
                printf("opcao invalida. tente novamente.\n");
        }
    } while (opcao != 5);

    return 0;
}
