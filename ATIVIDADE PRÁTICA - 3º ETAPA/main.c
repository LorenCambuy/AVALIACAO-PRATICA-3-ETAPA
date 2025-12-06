#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "contas.dat"
#define SENHA_ADMIN "12345678"

//função da estrutura de uma conta
struct Conta {
    int numero;  // Número da conta
    char nome[50]; // Nome do titular
    float saldo;   // Saldo da conta
};

//função para salvar TODAS as contas no arquivo
void salvarContas(struct Conta contas[], int num_contas) {

    FILE *arq = fopen(ARQUIVO, "wb"); // wb = reescreve tudo

    if (arq == NULL) {
        printf("ERRO AO ABRIR O ARQUIVO para salvar!\n");
        return;
    }

    fwrite(contas, sizeof(struct Conta), num_contas, arq);
    fclose(arq);
}

//função que carrega contas do arquivo
int carregarContas(struct Conta contas[]) {

    FILE *arq = fopen(ARQUIVO, "rb");

    if (arq == NULL) {
        return 0; // arquivo não existe ainda
    }

    int num_contas = 0;

    //Proteção: impede ultrapassar contas[100]
    while (num_contas < 100 &&
           fread(&contas[num_contas], sizeof(struct Conta), 1, arq) == 1) {
        num_contas++;
    }

    fclose(arq);
    return num_contas;
}

//função principal
int main() {

    struct Conta contas[100];
    int num_contas = carregarContas(contas);
    int opcao = 0;

    do {
        printf("\n------- BANCO FLOR DE LIZ -------\n");
        printf("1 - CRIAR CONTA\n");
        printf("2 - EXTRATO\n");
        printf("3 - DEPOSITO\n");
        printf("4 - SAQUE\n");
        printf("5 - TRANSFERENCIA\n");
        printf("6 - LISTAR TODAS AS CONTAS\n");
        printf("7 - SAIR\n");
        printf("----------------------------------\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        

        getchar(); // limpa quebra de linha pendente

    	//criar conta
        if (opcao == 1) {

            struct Conta conta_nova;
            conta_nova.numero = num_contas + 1;
            conta_nova.saldo = 0;

            printf("Nome do titular: ");
            scanf(" %49[^\n]", conta_nova.nome); // lê nome com espaços

            contas[num_contas] = conta_nova;
            num_contas++;

            salvarContas(contas, num_contas);

            printf("Conta criada com sucesso!\n");
            printf("\n");
            printf("Numero: %d | Titular: %s\n", conta_nova.numero, conta_nova.nome);
            
        }
		else if (opcao == 2) {   //extrato

            int numero;
            printf("Digite o numero da conta: ");
            scanf("%d", &numero);

            int encontrou = 0;

            for (int i = 0; i < num_contas; i++) {
                if (contas[i].numero == numero) {
                	
                	printf("\n");
                    printf("\n--- EXTRATO ---\n");
                    printf("Nome: %s\n", contas[i].nome);
                    printf("Numero: %d\n", contas[i].numero);
                    printf("Saldo: %.2f\n", contas[i].saldo);

                    encontrou = 1;
                    break;
                }
            }

            if (!encontrou) {
            	printf("\n");
                printf("Conta nao encontrada.\n");
            }
        }
        else if (opcao == 3) {  //deposito

            int numero;
            float valor;

            printf("Numero da conta: ");
            scanf("%d", &numero);

            printf("Valor do deposito: ");
            scanf("%f", &valor);

            int encontrou = 0;

            for (int i = 0; i < num_contas; i++) {
            	
                if (contas[i].numero == numero) {

                    contas[i].saldo += valor;
                    salvarContas(contas, num_contas);

					printf("\n");
                    printf("Deposito realizado! Novo saldo: %.2f\n", contas[i].saldo);

                    encontrou = 1;
                    break;
                }
            }

            if (!encontrou) {
            	
            	printf("\n");
                printf("Conta nao encontrada.\n");
            }
        }
        else if (opcao == 4) { //saque

            int numero;
            float valor;

            printf("Numero da conta: ");
            scanf("%d", &numero);

            printf("Valor do saque: ");
            scanf("%f", &valor);

            int encontrou = 0;

            for (int i = 0; i < num_contas; i++) {
                if (contas[i].numero == numero) {

                    if (contas[i].saldo >= valor) {

                        contas[i].saldo -= valor;
                        salvarContas(contas, num_contas);
						
						printf("\n");
                        printf("Saque realizado! Novo saldo: %.2f\n", contas[i].saldo);

                    } 
					else {
                    	printf("\n");
                        printf("Saldo insuficiente.\n");
                    }

                    encontrou = 1;
                    break;
                }
            }

            if (!encontrou) {
            	printf("\n");
                printf("Conta nao encontrada.\n");
            }
        }
        else if (opcao == 5) {    //transferencia

            int origem, destino;
            float valor;

            printf("Conta de origem: ");
            scanf("%d", &origem);

            printf("Conta de destino: ");
            scanf("%d", &destino);

            printf("Valor da transferencia: ");
            scanf("%f", &valor);

            int idx_origem = -1, idx_destino = -1;

            for (int i = 0; i < num_contas; i++) {
                if (contas[i].numero == origem) idx_origem = i;
                if (contas[i].numero == destino) idx_destino = i;
            }

            if (idx_origem == -1 || idx_destino == -1) {
            	printf("\n");
                printf("Conta de origem ou destino inexistente.\n");
            }
            else if (contas[idx_origem].saldo >= valor) {

                contas[idx_origem].saldo -= valor;
                contas[idx_destino].saldo += valor;

                salvarContas(contas, num_contas);
                
                printf("\n");
                printf("Transferencia realizada com sucesso!\n");

            } 
			else {
				printf("\n");
                printf("Saldo insuficiente na conta de origem.\n");
            }
        }
        else if (opcao == 6) { //lista todas as contas

            char senha[10];

            printf("Digite a senha do administrador: ");
            scanf("%s", senha);

            if (strcmp(senha, SENHA_ADMIN) != 0) {
            	printf("\n");
                printf("Senha incorreta! Acesso negado.\n");
            }
            else {
                printf("\n----- TODAS AS CONTAS -----\n");

                for (int i = 0; i < num_contas; i++) {
                    printf("Conta %d: Titular: %s | Saldo: %.2f\n",
                           contas[i].numero, contas[i].nome, contas[i].saldo);
                }
            }
        }

        else if (opcao == 7) {
        	printf("\n");
            printf("OBRIGADA POR ESCOLHER NOSSO BANCO, PROGRAMA ENCERRADO\n");
            break;
        }
        else {
        	printf("\n");
            printf("Opcao invalida.\n");
        }

    } while (opcao != 7);

    return 0;
}
