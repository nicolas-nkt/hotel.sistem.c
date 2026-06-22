// Autoria: @nicolas.nkt
#include <stdio.h>
#include <string.h>

// Estrutura que armazena os dados de cada quarto
struct Quartos {
    int numeros;              // Número do quarto
    int capacidade;           // Quantidade máxima de hóspedes
    float diarias;            // Valor da diária
    int ocupacoes;            // 0 = livre | 1 = reservado

    char hospede[50];         // Nome do hóspede principal
    int pessoas;              // Quantidade de pessoas hospedadas
    int diariasReservadas;    // Quantidade de diárias contratadas
};

// Protótipos das funções
void criarQuartos(struct Quartos quartos[]);
void mostrarQuartos(struct Quartos quartos[]);
void reservarQuartos(struct Quartos quartos[]);
void cancelarReserva(struct Quartos quartos[]);

/*
    Função responsável por criar os 10 quartos do hotel
    e definir seus preços, capacidades e status inicial.
*/
void criarQuartos(struct Quartos quartos[]) {

    int i;

    for(i = 0; i < 10; i++) {

        quartos[i].numeros = 1 + i; // Numeração dos quartos
        quartos[i].ocupacoes = 0;   // Todos começam livres

        // Quartos individuais
        if(i < 4) {
            quartos[i].diarias = 100.0;
            quartos[i].capacidade = 1;
        }

        // Quartos duplos
        else if(i < 7) {
            quartos[i].diarias = 250.0;
            quartos[i].capacidade = 2;
        }

        // Quartos familiares
        else {
            quartos[i].diarias = 400.0;
            quartos[i].capacidade = 4;
        }
    }
}

/*
    Exibe todos os quartos cadastrados
    mostrando preço, capacidade e status.
*/
void mostrarQuartos(struct Quartos quartos[]) {

    int i;

    printf("\nEsses sao todos os quartos\n\n");

    for(i = 0; i < 10; i++) {

        printf("Quarto %d\n", quartos[i].numeros);
        printf("Diaria: R$ %.2f\n", quartos[i].diarias);
        printf("Capacidade: %d pessoa(s)\n", quartos[i].capacidade);

        // Verifica se o quarto está livre ou reservado
        if(quartos[i].ocupacoes == 0) {
            printf("Status: Livre\n\n");
        } else {
            printf("Status: Reservado\n\n");
        }
    }
}

/*
    Realiza a reserva de um quarto.
    Solicita os dados do hóspede e calcula o valor total.
*/
void reservarQuartos(struct Quartos quartos[]) {

    int i;
    int encontrado = 0;
    int numero;

    char nome[50];
    int quantidadePessoas;
    int quantidadeDiarias;
    float valorTotal;

    printf("Digite o numero do quarto que deseja reservar: ");
    scanf("%d", &numero);

    // Procura o quarto informado
    for(i = 0; i < 10; i++) {

        if(quartos[i].numeros == numero) {
            encontrado = 1;
            break;
        }
    }

    // Caso não exista
    if(encontrado == 0) {
        printf("Quarto nao encontrado!\n");
        return;
    }

    // Caso já esteja reservado
    if(quartos[i].ocupacoes == 1) {
        printf("Quarto ja esta reservado!\n");
        return;
    }

    printf("Quarto encontrado!\n");
    printf("Diaria: R$ %.2f\n", quartos[i].diarias);
    printf("Capacidade: %d pessoa(s)\n", quartos[i].capacidade);

    // Coleta dados da reserva
    printf("Digite o nome do hospede principal: ");
    scanf("%s", nome);

    printf("Digite a quantidade de pessoas hospedadas: ");
    scanf("%d", &quantidadePessoas);

    // Verifica se a quantidade de hóspedes cabe no quarto
    if(quantidadePessoas > quartos[i].capacidade) {
        printf("Quantidade de pessoas excede a capacidade do quarto!\n");
        return;
    }

    printf("Digite a quantidade de diarias: ");
    scanf("%d", &quantidadeDiarias);

    // Calcula o valor total da estadia
    valorTotal = quantidadeDiarias * quartos[i].diarias;

    // Exibe o resumo da reserva
    printf("\n====== Resumo da Reserva ======\n");
    printf("Hospede: %s\n", nome);
    printf("Quarto: %d\n", quartos[i].numeros);
    printf("Pessoas: %d\n", quantidadePessoas);
    printf("Diarias: %d\n", quantidadeDiarias);
    printf("Valor total: R$ %.2f\n", valorTotal);

    // Salva os dados da reserva
    quartos[i].pessoas = quantidadePessoas;
    quartos[i].diariasReservadas = quantidadeDiarias;
    strcpy(quartos[i].hospede, nome);

    // Marca o quarto como reservado
    quartos[i].ocupacoes = 1;

    printf("\nReserva realizada com sucesso!\n");
}

/*
    Permite cancelar uma reserva existente.
*/
void cancelarReserva(struct Quartos quartos[]) {

    int numero;
    int i;
    char opcao;

    printf("Digite o numero do quarto: ");
    scanf("%d", &numero);

    // Procura o quarto informado
    for(i = 0; i < 10; i++) {

        if(quartos[i].numeros == numero) {

            // Verifica se existe reserva
            if(quartos[i].ocupacoes == 0) {
                printf("Esse quarto nao possui reserva.\n");
                return;
            }

            // Mostra os dados da reserva
            printf("\n=== DADOS DA RESERVA ===\n");
            printf("Quarto: %d\n", quartos[i].numeros);
            printf("Hospede: %s\n", quartos[i].hospede);
            printf("Pessoas: %d\n", quartos[i].pessoas);
            printf("Diarias reservadas: %d\n", quartos[i].diariasReservadas);
            printf("Valor da diaria: R$ %.2f\n", quartos[i].diarias);

            printf("\nDeseja cancelar esta reserva? (S/N): ");
            scanf(" %c", &opcao);

            // Cancela a reserva
            if(opcao == 'S' || opcao == 's') {

                quartos[i].ocupacoes = 0;

                strcpy(quartos[i].hospede, "");

                quartos[i].pessoas = 0;
                quartos[i].diariasReservadas = 0;

                printf("Reserva cancelada!\n");

            } else {

                printf("Cancelamento abortado!\n");
            }

            return;
        }
    }

    printf("Quarto nao encontrado!\n");
}

/*
    Função principal do programa.
    Exibe o menu e chama as funções correspondentes.
*/
int main() {

    struct Quartos quartos[10];

    // Inicializa os quartos
    criarQuartos(quartos);

    int opcao;

    do {

        printf("\n===== SISTEMA HOTEL =====\n");
        printf("1 - Listar quartos\n");
        printf("2 - Fazer reserva\n");
        printf("3 - Cancelar reserva\n");
        printf("4 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {

            case 1:
                mostrarQuartos(quartos);
                break;

            case 2:
                reservarQuartos(quartos);
                break;

            case 3:
                cancelarReserva(quartos);
                break;

            case 4:
                printf("Sistema encerrado.\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while(opcao != 4);

    return 0;
}
// Autoria: @nicolas.nkt
