#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int numeroConta;
    char nome[40];
    char cpf[15];
    char telefone[20];
    float saldo;
} Conta;

int busca(Conta contas[], int qtd, int numero);
void cadastrar(Conta contas[], int *qtd, int novaConta);
void consultarSaldo(Conta contas[], int qtd, int numero);
void deposito(Conta contas[], int qtd, int numero);
void saque(Conta contas[], int qtd, int numero);
void exibirTodas(Conta contas[], int qtd);

int main() {
    Conta contas[MAX];
    int qtd = 0;
    int opc, numero;

    do {
        printf("\nMENU\n");
        printf("1 - Cadastrar conta\n");
        printf("2 - Consultar saldo\n");
        printf("3 - Deposito\n");
        printf("4 - Saque\n");
        printf("5 - Exibir todas\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opc);

        switch(opc) {
            case 1:
                printf("Número da nova conta: ");
                scanf("%d", &numero);
                cadastrar(contas, &qtd, numero);
                break;
            case 2:
                printf("Número da conta: ");
                scanf("%d", &numero);
                consultarSaldo(contas, qtd, numero);
                break;
            case 3:
                printf("Número da conta: ");
                scanf("%d", &numero);
                deposito(contas, qtd, numero);
                break;
            case 4:
                printf("Número da conta: ");
                scanf("%d", &numero);
                saque(contas, qtd, numero);
                break;
            case 5:
                exibirTodas(contas, qtd);
                break;
        }
    } while(opc != 0);

    return 0;
}

int busca(Conta contas[], int qtd, int numero) {
    if (qtd == 0)
        return -1;

    for (int i = 0; i < qtd; i++) {
        if (contas[i].numeroConta == numero)
            return i;
    }
    return -2;
}

void cadastrar(Conta contas[], int *qtd, int novaConta) {
    int pos = busca(contas, *qtd, novaConta);

    if (pos >= 0) {
        printf("Conta ja cadastrada!\n");
        return;
    }

    strcpy(contas[*qtd].nome, "");
    contas[*qtd].numeroConta = novaConta;

    printf("Nome: ");
    scanf(" %s", contas[*qtd].nome);
    printf("CPF: ");
    scanf(" %s", contas[*qtd].cpf);
    printf("Telefone: ");
    scanf(" %s", contas[*qtd].telefone);
    contas[*qtd].saldo = 0;

    (*qtd)++;
    printf("Conta cadastrada com sucesso.\n");
}

void consultarSaldo(Conta contas[], int qtd, int numero) {
    int pos = busca(contas, qtd, numero);

    if (pos < 0) {
        printf("Conta nao encontrada!\n");
        return;
    }

    printf("Saldo da conta %d: R$ %.2f\n", numero, contas[pos].saldo);
}

void deposito(Conta contas[], int qtd, int numero) {
    int pos = busca(contas, qtd, numero);

    if (pos < 0) {
        printf("Conta nao encontrada!\n");
        return;
    }

    float valor;
    printf("Valor do deposito: ");
    scanf("%f", &valor);

    contas[pos].saldo += valor;
    printf("Deposito realizado!\n");
}

void saque(Conta contas[], int qtd, int numero) {
    int pos = busca(contas, qtd, numero);

    if (pos < 0) {
        printf("Conta nao encontrada!\n");
        return;
    }

    float valor;
    printf("Valor do saque: ");
    scanf("%f", &valor);

    if (contas[pos].saldo >= valor) {
        contas[pos].saldo -= valor;
        printf("Saque efetuado.\n");
    } else {
        printf("Saldo insuficiente.\n");
    }
}

void exibirTodas(Conta contas[], int qtd) {
    for (int i = 0; i < qtd; i++) {
        printf("\nConta %d\n", contas[i].numeroConta);
        printf("Nome: %s\n", contas[i].nome);
        printf("Telefone: %s\n", contas[i].telefone);
    }
}
