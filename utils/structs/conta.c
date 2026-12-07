#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "../utilidades/utilidades.h"
#include "usuario.h"
#include "movimentacao.h"
#include "conta.h"

void Inicializar_Banco_Contas(struct BANCO_CONTAS* banco_contas){
    if(banco_contas != NULL){
        banco_contas->total_contas = 0;
        banco_contas->ID_atual_contas = 1;
        FILE* bin_banco_contas = fopen("./data/banco_contas.bin", "rb");
        if(bin_banco_contas == NULL){
            int opcao = 0;
            limpatela();
            printf("ERRO AO ABRIR O BANCO DE CONTAS!\n");
            printf("\nDeseja tentar criar o arquivo? (caso ja exista, seus dados e relacionados serao apagados!)\n");
            printf("(1) - Sim || (*) - Nao [digite outra opcao]\n");
            scanf("%d", &opcao);

            if(opcao == 1){
                bin_banco_contas = fopen("./data/banco_contas.bin", "wb");
                if(bin_banco_contas == NULL){
                    limpatela();
                    printf("ERRO AO TENTAR CRIAR O BANCO DE CONTAS!\n");
                    exit(10);
                }
                else{
                    if((fwrite(&(banco_contas->total_contas), sizeof(int), 1, bin_banco_contas) != 1) || (fwrite(&(banco_contas->ID_atual_contas), sizeof(int), 1, bin_banco_contas) != 1)){
                        limpatela();
                        printf("ERRO NA ESCRITA INICIAL DO TOTAL E ID DE CONTAS!\n");
                        exit(12);
                    }
                    fclose(bin_banco_contas);
                    remove("./data/banco_movimentacoes.bin");
                    bin_banco_contas = fopen("./data/banco_contas.bin", "rb");
                }
            }
            else{
                limpatela();
                printf("PROGRAMA ENCERRADO!\n");
                exit(11);
            }
            
            if(bin_banco_contas == NULL){
                limpatela();
                printf("ERRO NOVAMENTE AO ABRIR O BANCO DE CONTAS!\n");
                exit(5);
            }
        }

        if((fread(&(banco_contas->total_contas), sizeof(int), 1, bin_banco_contas) != 1) || (fread(&(banco_contas->ID_atual_contas), sizeof(int), 1, bin_banco_contas) != 1)){
            limpatela();
            printf("ERRO NA LEITURA INICIAL DO TOTAL E ID DE CONTAS!\n");
            exit(13);
        }

        banco_contas->tamanho_vetor = (banco_contas->total_contas) + 5;

        struct CONTA* ponteiro_temp = (struct CONTA*) malloc((banco_contas->tamanho_vetor) * sizeof(struct CONTA));

        if(ponteiro_temp == NULL){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL ALOCAR MEMORIA PARA CONTAS!\n");
            exit(1);
        }
        else{
            banco_contas->contas = ponteiro_temp;
            if(banco_contas->total_contas > 0){
                if((fread(banco_contas->contas, sizeof(struct CONTA), banco_contas->total_contas, bin_banco_contas)) != banco_contas->total_contas){
                    limpatela();
                    printf("ERRO! NAO FOI POSSIVEL CARREGAR A QUANTIDADE CORRETA DE CONTAS!\n");
                    exit(6);
                }
            }
        }

        fclose(bin_banco_contas);
    }

    return;
}

int BuscaIndiceContaPorID(const struct BANCO_CONTAS* banco_contas, const int* ID_Desejado){
    for(int i=0; i<(banco_contas->total_contas); i++){
        if(((banco_contas->contas+i)->ID_Conta) == (*ID_Desejado)){
            return i;
        }
    }
    
    return -1;
}

int ContaTemMovimentacao(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const int* ID_Desejado){
    for(int i=0; i<(banco_movimentacoes->total_movimentacoes); i++){
        if(((banco_movimentacoes->movimentacoes+i)->ID_ContaOrigem) == (*ID_Desejado) || ((banco_movimentacoes->movimentacoes+i)->ID_ContaDestino) == (*ID_Desejado)){
            return 1;
        }
    }

    return 0;
}

void CadastrarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_usuarios->total_usuarios) == 0){
        printf("Nao ha usuarios registrados para criacao de conta.");
        aperteENTER();
        return;
    }
    // Define a posição atual do vetor
    int i = (banco_contas->total_contas);
    struct CONTA* conta_atual = (banco_contas->contas+i);

    // Valida a leitura do ID do usuario titular da conta e atribui no final
    limpabuffer();
    int ID_Usuario_temp;
    while(1){
        printf("Digite o ID do titular da conta (apenas numeros positivos | digite um negativo para cancelar): ");
        int LeituraValida = scanf("%d", &ID_Usuario_temp);
        limpatela();

        if(LeituraValida != 1){
            printf("ID invalido! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(ID_Usuario_temp < 0){
            printf("Numero negativo digitado.");
            aperteENTER();
            return;
        }
        else if(ID_Usuario_temp == 0){
            printf("Erro! O admin padrao nao e um usuario valido! Digite novamente.\n");
            limpabuffer();
        }
        else if(BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Usuario_temp) == -1){
            printf("Usuario inexistente! Digite novamente.\n");
            limpabuffer();
        }
        else{
            break;
        }
    }
    conta_atual->ID_Usuario = ID_Usuario_temp;

    // Valida a leitura do tipo da conta e atribui no final, convertendo o int para enum
    limpabuffer();
    int tipo_conta_temp;
    while(1){
        printf("Tipos de conta disponiveis:\n(1) = CORRENTE || (2) = POUPANÇA || (3) = MISTA\nDigite o tipo de conta (apenas numeros): ");
        int LeituraValida = scanf("%d", &tipo_conta_temp);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(tipo_conta_temp < 1 || tipo_conta_temp > 3){
            printf("Opcao indisponivel. Digite novamente.\n");
            limpabuffer();
        }
        else{
            break;
        }
    }
    conta_atual->tipo_conta = (TIPO_CONTA)tipo_conta_temp;

    // Valida a leitura do saldo da conta e atribui no final, convertendo de reais para centavos (para minimizar erros)
    limpabuffer();
    double saldo_temp;
    while(1){
        printf("Digite o saldo da conta (no formato RR.CC): ");
        int LeituraValida = scanf("%lf", &saldo_temp);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(saldo_temp < 0.0){
            printf("Erro! Nao aceitamos saldo negativo. Digite novamente.\n");
            limpabuffer();
        }
        else{
            break;
        }
    }
    conta_atual->saldo = (long long int) (round(saldo_temp * 100.00));

    // Atribui o ID atual e o incrementa
    conta_atual->ID_Conta = banco_contas->ID_atual_contas;
    (banco_contas->ID_atual_contas)++;

    // Incrementa o total de contas cadastradas
    (banco_contas->total_contas)++;

    if((banco_contas->total_contas) == (banco_contas->tamanho_vetor)){
        struct CONTA* ponteiro_temp = (struct CONTA*) realloc(banco_contas->contas, ((banco_contas->tamanho_vetor)+5) * sizeof(struct CONTA));

        if(ponteiro_temp == NULL){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL AUMENTAR O NUMERO DE CONTAS!\n");
            exit(2);
        }
        else{
            banco_contas->contas = ponteiro_temp;
            banco_contas->tamanho_vetor += 5;
        }
    }

    limpatela();
    aperteENTER();
    return;
}

void ConsultarConta(struct BANCO_CONTAS* banco_contas){
    limpatela();
    if((banco_contas->total_contas) == 0){
        printf("Nao ha contas registradas.");
        aperteENTER();
        return;
    }
    // Valida a leitura do ID desejado
    limpabuffer();
    int ID_Desejado;
    while(1){
        printf("Digite o ID da CONTA que deseja CONSULTAR (apenas numeros positivos | digite um negativo para encerrar): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(ID_Desejado < 0){
            printf("Numero negativo digitado.");
            aperteENTER();
            return;
        }
        else{
            break;
        }
    }

    // Verifica se esse ID existe no vetor e pega o indice da conta que o possui; A função retorna -1 caso o ID não seja encontrado 
    int i = BuscaIndiceContaPorID(banco_contas, &ID_Desejado);
    if(i != -1){
        limpatela();
        const struct CONTA* conta_escolhida = (banco_contas->contas+i);

        printf("ID da Conta: %d\n", conta_escolhida->ID_Conta);
        printf("ID do Titular da Conta: %d\n", conta_escolhida->ID_Usuario);
        switch(conta_escolhida->tipo_conta){
            case CORRENTE: printf("Tipo de Conta: CORRENTE\n"); break;
            case POUPANÇA: printf("Tipo de Conta: POUPANÇA\n"); break;
            case MISTA: printf("Tipo de Conta: MISTA\n"); break;
        }
        long long int reais = (conta_escolhida->saldo)/100;
        long long int centavos = (conta_escolhida->saldo)%100;
        printf("Saldo da Conta: R$%lld.%02lld\n", reais, centavos);

        aperteENTER();
    }

    else{
        limpatela();
        printf("Conta nao encotrada.");
        aperteENTER();
    }

    return;
}

void AlterarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_contas->total_contas) == 0){
        printf("Nao ha contas registradas.");
        aperteENTER();
        return;
    }
    // Valida a leitura do ID desejado
    limpabuffer();
    int ID_Desejado;
    while(1){
        printf("Digite o ID da CONTA que deseja ALTERAR (apenas numeros positivos || digite um negativo para cancelar): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(ID_Desejado < 0){
            printf("Numero negativo digitado.");
            aperteENTER();
            return;
        }
        else{
            break;
        }
    }

    // Verifica se esse ID existe no vetor e pega o indice da conta que o possui; A função retorna -1 caso o ID não seja encontrado 
    int i = BuscaIndiceContaPorID(banco_contas, &ID_Desejado);
    if(i != -1){
        if(ContaTemMovimentacao(banco_movimentacoes, &ID_Desejado)){
            limpatela();
            printf("Nao e permitido ALTERAR dados de CONTAS com movimentacoes ativas.");
            aperteENTER();
            return;
        }

        else{
            int opcao;
            struct CONTA* conta_escolhida = (banco_contas->contas+i);
            do{
                limpatela();
                limpabuffer();
                printf("Dados da Conta de ID < %d > -\n", conta_escolhida->ID_Conta);
                printf("ID do Titular da Conta: %d\n", conta_escolhida->ID_Usuario);
                switch(conta_escolhida->tipo_conta){
                    case CORRENTE: printf("Tipo de Conta: CORRENTE\n"); break;
                    case POUPANÇA: printf("Tipo de Conta: POUPANÇA\n"); break;
                    case MISTA: printf("Tipo de Conta: MISTA\n"); break;
                }
                long long int reais = (conta_escolhida->saldo)/100;
                long long int centavos = (conta_escolhida->saldo)%100;
                printf("Saldo da Conta: R$%lld.%02lld\n", reais, centavos);

                printf("\nCampos disponiveis para alteracao:\n");
                printf("(1) - ID Titular || (2) - Tipo de Conta || (3) - Saldo || (*) - Sair (Digite outra opcao)\nDigite a opcao desejada: ");
                int leitura = scanf("%d", &opcao);
                if(leitura != 1){
                    limpatela();
                    aperteENTER();
                    return;
                }
                limpatela();
                switch(opcao){
                    case 1:
                    limpabuffer();
                    // Valida a leitura do ID do usuario titular da conta e atribui no final
                    int ID_Usuario_temp;
                    while(1){
                        printf("Digite o novo ID do titular da conta (apenas numeros positivos | digite um negativo para cancelar): ");
                        int LeituraValida = scanf("%d", &ID_Usuario_temp);
                        limpatela();

                        if(LeituraValida != 1){
                            printf("ID invalido! Digite apenas numeros.\n");
                            limpabuffer();
                        }
                        else if(ID_Desejado < 0){
                            printf("Numero negativo digitado.");
                            aperteENTER();
                            break;
                        }
                        else if(ID_Usuario_temp == 0){
                            printf("Erro! O admin padrao nao e um usuario valido! Digite novamente.\n");
                            limpabuffer();
                        }
                        else if(BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Usuario_temp) == -1){
                            printf("Usuario inexistente! Digite novamente.\n");
                            limpabuffer();
                        }
                        else{
                            break;
                        }
                    }
                    if(ID_Desejado > 0){
                        conta_escolhida->ID_Usuario = ID_Usuario_temp;
                    }
                    break;

                    case 2:
                    limpabuffer();
                    // Valida a leitura do tipo da conta e atribui no final, convertendo o int para enum
                    int tipo_conta_temp;
                    while(1){
                        printf("Tipos de conta disponiveis:\n(1) = CORRENTE || (2) = POUPANÇA || (3) = MISTA\nDigite o tipo de conta (apenas numeros): ");
                        int LeituraValida = scanf("%d", &tipo_conta_temp);
                        limpatela();

                        if(LeituraValida != 1){
                            printf("Erro! Digite apenas numeros.\n");
                            limpabuffer();
                        }
                        else if(tipo_conta_temp < 1 || tipo_conta_temp > 3){
                            printf("Opcao indisponivel. Digite novamente.\n");
                            limpabuffer();
                        }
                        else{
                            break;
                        }
                    }
                    conta_escolhida->tipo_conta = (TIPO_CONTA)tipo_conta_temp;
                    break;

                    case 3:
                    limpabuffer();
                    // Valida a leitura do saldo da conta e atribui no final, convertendo de reais para centavos (para minimizar erros)
                    double saldo_temp;
                    while(1){
                        printf("Digite o saldo da conta (no formato RR.CC): ");
                        int LeituraValida = scanf("%lf", &saldo_temp);
                        limpatela();

                        if(LeituraValida != 1){
                            printf("Erro! Digite apenas numeros.\n");
                            limpabuffer();
                        }
                        else if(saldo_temp < 0.0){
                            printf("Erro! Nao aceitamos saldo negativo. Digite novamente.\n");
                            limpabuffer();
                        }
                        else{
                            break;
                        }
                    }
                    conta_escolhida->saldo = (long long int) (round(saldo_temp * 100.00));
                    break;

                    default:
                    limpatela();
                    aperteENTER();
                    break;
                }

            } while(opcao >= 1 && opcao<=3);
        }
    }

    else{
        limpatela();
        printf("Conta nao encontrada.");
        aperteENTER();
    }

    return;
}

void DeletarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_MOVIMENTACOES* banco_movimentacoes){
    limpatela();
    if((banco_contas->total_contas) == 0){
        printf("Nao ha contas registradas.");
        aperteENTER();
        return;
    }
    // Valida a leitura do ID desejado
    limpabuffer();
    int ID_Desejado;
    while(1){
        printf("Digite o ID da CONTA que deseja DELETAR (apenas numeros): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(ID_Desejado < 0){
            printf("Numero negativo digitado.");
            aperteENTER();
            return;
        }
        else{
            break;
        }
    }

    // Verifica se esse ID existe no vetor e pega o indice da conta que o possui; A função retorna -1 caso o ID não seja encontrado 
    int i = BuscaIndiceContaPorID(banco_contas, &ID_Desejado);
    if(i != -1){
        if(ContaTemMovimentacao(banco_movimentacoes, &ID_Desejado)){
            limpatela();
            printf("Nao e permitido DELETAR CONTAS com movimentacoes ativas.");
            aperteENTER();
            return;
        }

        else{
            limpatela();
            limpabuffer();

            struct CONTA* conta_escolhida = (banco_contas->contas+i);

            printf("Dados da Conta de ID < %d > -\n", conta_escolhida->ID_Conta);
            printf("ID do Titular da Conta: %d\n", conta_escolhida->ID_Usuario);
            switch(conta_escolhida->tipo_conta){
                case CORRENTE: printf("Tipo de Conta: CORRENTE\n"); break;
                case POUPANÇA: printf("Tipo de Conta: POUPANÇA\n"); break;
                case MISTA: printf("Tipo de Conta: MISTA\n"); break;
            }
            long long int reais = (conta_escolhida->saldo)/100;
            long long int centavos = (conta_escolhida->saldo)%100;
            printf("Saldo da Conta: R$%lld.%02lld\n", reais, centavos);

            printf("\nTEM CERTEZA QUE DESEJA DELETAR ESSA CONTA?\n");
            printf("(1) - Sim; deletar e sair || (*) - Nao; cancelar e sair (Digite outra opcao)\nDigite a opcao desejada: ");
            int opcao;
            scanf("%d", &opcao);
            limpatela();
            if(opcao == 1){
                for(int j=i; j<((banco_contas->total_contas) - 1); j++){
                    *(banco_contas->contas+j) = *(banco_contas->contas+j+1);
                }
                if((banco_contas->total_contas) > 0){
                    (banco_contas->total_contas)--;
                }

                int espacos_vazios = ((banco_contas->tamanho_vetor) - (banco_contas->total_contas));
                if(espacos_vazios > 5){
                    struct CONTA* ponteiro_temp = (struct CONTA*) realloc(banco_contas->contas, ((banco_contas->total_contas)+5) * sizeof(struct CONTA));

                    if(ponteiro_temp == NULL){
                        limpatela();
                        printf("ERRO! NAO FOI POSSIVEL REALOCAR O BANCO DE CONTAS!\n");
                        exit(3);
                    }
                    else{
                        banco_contas->contas = ponteiro_temp;
                        banco_contas->tamanho_vetor = ((banco_contas->total_contas) + 5);
                    }
                }

                printf("Conta deletada.");
                aperteENTER();
                return;
            }
            else{
                limpatela();
                printf("Acao cancelada.");
                aperteENTER();
                return;
            }
        }
    }

    else{
        limpatela();
        printf("Conta nao encontrada.");
        aperteENTER();
        return;
    }

    return;
}

void MostrarContas(const struct BANCO_CONTAS* banco_contas){
    limpatela();
    if((banco_contas->total_contas) > 0){
        const struct CONTA* conta_atual = (banco_contas->contas);

        for(int i=0; i<(banco_contas->total_contas); i++){
            printf("ID da Conta: %d\n", (conta_atual+i)->ID_Conta);
            printf("ID do Titular da Conta: %d\n", (conta_atual+i)->ID_Usuario);
            switch((conta_atual+i)->tipo_conta){
                case CORRENTE: printf("Tipo de Conta: CORRENTE\n"); break;
                case POUPANÇA: printf("Tipo de Conta: POUPANÇA\n"); break;
                case MISTA: printf("Tipo de Conta: MISTA\n"); break;
            }
            long long int reais = ((conta_atual+i)->saldo)/100;
            long long int centavos = ((conta_atual+i)->saldo)%100;
            printf("Saldo da Conta: R$ %lld.%02lld\n\n", reais, centavos);
        }

        aperteENTER();
            
    }

    else{
        limpatela();
        printf("Nao ha contas em nosso banco de dados.");
        aperteENTER();
    }

    return;
}

void Salvar_Banco_Contas(const struct BANCO_CONTAS* banco_contas){
    FILE* bin_banco_contas = fopen("./data/banco_contas.bin", "wb");
    if(bin_banco_contas == NULL){
        limpatela();
        printf("ERRO AO ABRIR O BANCO DE CONTAS!\n");
        exit(5);
    }

    if((fwrite(&(banco_contas->total_contas), sizeof(int), 1, bin_banco_contas) != 1) || (fwrite(&(banco_contas->ID_atual_contas), sizeof(int), 1, bin_banco_contas) != 1)){
        limpatela();
        printf("ERRO NA ESCRITA FINAL DO TOTAL E ID DE CONTAS!\n");
        exit(14);
    }

    if((banco_contas->total_contas) > 0){
        if((fwrite(banco_contas->contas, sizeof(struct CONTA), banco_contas->total_contas, bin_banco_contas)) != banco_contas->total_contas){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL SALVAR A QUANTIDADE CORRETA DE CONTAS!\n");
            exit(7);
        }
    }

    fclose(bin_banco_contas);
    return;
}