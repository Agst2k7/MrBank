#include <stdio.h>
#include <math.h>
#include "../utilitades/UTILIDADES.h"
#include "USUARIO.h"
#include "MOVIMENTACAO.h"
#include "CONTA.h"

void Inicializar_Banco_Contas(struct BANCO_CONTAS* banco_contas){
    if(banco_contas != NULL){
        banco_contas->total_contas = 0;
        banco_contas->ID_atual_contas = 1;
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
    if((banco_usuarios->total_usuarios) == 0){
        printf("\nNao ha usuarios registrados. Retornando...\n");
        return;
    }
    // Verifica se há espaço no vetor
    if((banco_contas->total_contas) < MAX_CONTAS){
        // Define a posição atual do vetor
        int i = (banco_contas->total_contas);

        // Valida a leitura do ID do usuario titular da conta e atribui no final
        int ID_Usuario_temp;
        while(1){
            printf("\nDigite o ID do titular da conta (apenas numeros): ");
            limpabuffer();
            int LeituraValida = scanf("%d", &ID_Usuario_temp);

            if(LeituraValida != 1){
                printf("\nID invalido! Digite apenas numeros.\n");
            }
            else if(BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Usuario_temp) == -1){
                printf("\nUsuario inexistente! Digite novamente.\n");
            }
            else{
                break;
            }
        }
        (banco_contas->contas+i)->ID_Usuario = ID_Usuario_temp;

        // Valida a leitura do tipo da conta e atribui no final, convertendo o int para enum
        int tipo_conta_temp;
        while(1){
            printf("\nTipos de conta disponiveis:\n(1) = Corrente || (2) = Poupança || (3) = Mista\nDigite o tipo de conta (apenas numeros): ");
            limpabuffer();
            int LeituraValida = scanf("%d", &tipo_conta_temp);

            if(LeituraValida != 1){
                printf("\nErro! Digite apenas numeros.\n");
            }
            else if(tipo_conta_temp < 1 || tipo_conta_temp > 3){
                printf("\nOpcao indisponivel. Digite novamente.\n");
            }
            else{
                break;
            }
        }
        (banco_contas->contas+i)->tipo_conta = (TIPO_CONTA)tipo_conta_temp;

        // Valida a leitura do saldo da conta e atribui no final, convertendo de reais para centavos (para minimizar erros)
        double saldo_temp;
        while(1){
            printf("\nDigite o saldo da conta (no formato RR.CC): ");
            limpabuffer();
            int LeituraValida = scanf("%lf", &saldo_temp);

            if(LeituraValida != 1){
                printf("\nErro!\nDigite apenas numeros.\n");
            }
            else if(saldo_temp < 0.0){
                printf("\nErro! Nao aceitamos saldo negativo.\nDigite novamente.\n");
            }
            else{
                break;
            }
        }
        (banco_contas->contas+i)->saldo = (long long int) (round(saldo_temp * 100.00));

        // Atribui o ID atual e o incrementa
        (banco_contas->contas+i)->ID_Conta = banco_contas->ID_atual_contas;
        (banco_contas->ID_atual_contas)++;

        // Incrementa o total de contas cadastradas
        (banco_contas->total_contas)++;

        limpabuffer();
        printf("\nPressione ENTER para avançar...");
        limpabuffer();
    }
    
    else{
        printf("\nMaximo de contas atingido! Retornando...\n");
    }

    return;
}

void ConsultarConta(struct BANCO_CONTAS* banco_contas){
    if((banco_contas->total_contas) == 0){
        printf("\nNao ha contas registradas. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID da CONTA que deseja CONSULTAR (apenas numeros): ");
        limpabuffer();
        int LeituraValida = scanf("%d", &ID_Desejado);

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.\n");
        }
        else{
            break;
        }
    }

    // Verifica se esse ID existe no vetor e pega o indice da conta que o possui; A função retorna -1 caso o ID não seja encontrado 
    int i = BuscaIndiceContaPorID(banco_contas, &ID_Desejado);
    if(i != -1){
        printf("\nID da Conta: %d\n", (banco_contas->contas+i)->ID_Conta);
        printf("ID do Titular da Conta: %d\n", (banco_contas->contas+i)->ID_Usuario);
        switch((banco_contas->contas+i)->tipo_conta){
            case CORRENTE: printf("Tipo de Conta: Corrente\n"); break;
            case POUPANÇA: printf("Tipo de Conta: Poupança\n"); break;
            case MISTA: printf("Tipo de Conta: MISTA\n"); break;
        }
        long long int reais = ((banco_contas->contas+i)->saldo)/100;
        long long int centavos = ((banco_contas->contas+i)->saldo)%100;
        printf("Saldo da Conta: R$%lld.%02lld\n", reais, centavos);

        limpabuffer();
        printf("\nPressione ENTER para avançar...");
        limpabuffer();
    }

    else{
        printf("\nConta nao encotrada. Retornando...\n");
    }

    return;
}

void AlterarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_USUARIOS* banco_usuarios){
    if((banco_contas->total_contas) == 0){
        printf("\nNao ha contas registradas. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID da CONTA que deseja ALTERAR (apenas numeros): ");
        limpabuffer();
        int LeituraValida = scanf("%d", &ID_Desejado);

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.\n");
        }
        else{
            break;
        }
    }

    // Verifica se esse ID existe no vetor e pega o indice da conta que o possui; A função retorna -1 caso o ID não seja encontrado 
    int i = BuscaIndiceContaPorID(banco_contas, &ID_Desejado);
    if(i != -1){
        if(ContaTemMovimentacao(banco_movimentacoes, &ID_Desejado)){
            printf("\nNao e permitido ALTERAR dados de CONTAS com movimentacoes ativas.\nRetornando...\n");
        }

        else{
            int opcao;
            do{
                printf("\nDados da Conta de ID < %d > -\n", (banco_contas->contas+i)->ID_Conta);
                printf("ID do Titular da Conta: %d\n", (banco_contas->contas+i)->ID_Usuario);
                switch((banco_contas->contas+i)->tipo_conta){
                    case CORRENTE: printf("Tipo de Conta: Corrente\n"); break;
                    case POUPANÇA: printf("Tipo de Conta: Poupança\n"); break;
                    case MISTA: printf("Tipo de Conta: MISTA\n"); break;
                }
                long long int reais = ((banco_contas->contas+i)->saldo)/100;
                long long int centavos = ((banco_contas->contas+i)->saldo)%100;
                printf("Saldo da Conta: R$%lld.%02lld\n", reais, centavos);

                printf("\nCampos disponiveis para alteracao:\n");
                printf("(1) - ID Titular || (2) - Tipo de Conta || (3) - Saldo || (*) - Sair (Digite outra opcao)\nDigite a opcao desejada: ");
                limpabuffer();
                scanf("%d", &opcao);

                switch(opcao){
                    case 1:
                    // Valida a leitura do ID do usuario titular da conta e atribui no final
                    int ID_Usuario_temp;
                    while(1){
                        printf("\nDigite o ID do novo titular da conta (apenas numeros): ");
                        limpabuffer();
                        int LeituraValida = scanf("%d", &ID_Usuario_temp);

                        if(LeituraValida != 1){
                            printf("\nID invalido! Digite apenas numeros.\n");
                        }
                        else if(BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Usuario_temp) == -1){
                            printf("\nUsuario inexistente! Digite novamente.\n");
                        }
                        else{
                            break;
                        }
                    }
                    (banco_contas->contas+i)->ID_Usuario = ID_Usuario_temp;
                    break;

                    case 2:
                    // Valida a leitura do tipo da conta e atribui no final, convertendo o int para enum
                    int tipo_conta_temp;
                    while(1){
                        printf("\nTipos de conta disponiveis:\n(1) = Corrente || (2) = Poupança || (3) = Mista\nDigite o tipo de conta (apenas numeros): ");
                        limpabuffer();
                        int LeituraValida = scanf("%d", &tipo_conta_temp);

                        if(LeituraValida != 1){
                            printf("\nErro! Digite apenas numeros.\n");
                        }
                        else if(tipo_conta_temp < 1 || tipo_conta_temp > 3){
                            printf("\nOpcao indisponivel. Digite novamente.\n");
                        }
                        else{
                            break;
                        }
                    }
                    (banco_contas->contas+i)->tipo_conta = (TIPO_CONTA)tipo_conta_temp;
                    break;

                    case 3:
                    // Valida a leitura do saldo da conta e atribui no final, convertendo de reais para centavos (para minimizar erros)
                    double saldo_temp;
                    while(1){
                        printf("\nDigite o saldo da conta (no formato RR.CC): ");
                        limpabuffer();
                        int LeituraValida = scanf("%lf", &saldo_temp);

                        if(LeituraValida != 1){
                            printf("\nErro!\nDigite apenas numeros.\n");
                        }
                        else if(saldo_temp < 0.0){
                            printf("\nErro! Nao aceitamos saldo negativo.\nDigite novamente.\n");
                        }
                        else{
                            break;
                        }
                    }
                    (banco_contas->contas+i)->saldo = (long long int) (round(saldo_temp * 100.00));
                    break;

                    default:
                    printf("\nSaindo...\n");
                    break;
                }

            } while(opcao >= 1 && opcao<=3);
        }
    }

    else{
        printf("\nConta nao encontrada. Retornando...\n");
    }

    return;
}

void DeletarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_MOVIMENTACOES* banco_movimentacoes){
    if((banco_contas->total_contas) == 0){
        printf("\nNao ha contas registradas. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID da CONTA que deseja DELETAR (apenas numeros): ");
        limpabuffer();
        int LeituraValida = scanf("%d", &ID_Desejado);

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.\n");
        }
        else{
            break;
        }
    }

    // Verifica se esse ID existe no vetor e pega o indice da conta que o possui; A função retorna -1 caso o ID não seja encontrado 
    int i = BuscaIndiceContaPorID(banco_contas, &ID_Desejado);
    if(i != -1){
        if(ContaTemMovimentacao(banco_movimentacoes, &ID_Desejado)){
            printf("\nNao e permitido DELETAR CONTAS com movimentacoes ativas.\nRetornando...\n");
        }

        else{
            printf("\nDados da Conta de ID < %d > -\n", (banco_contas->contas+i)->ID_Conta);
            printf("ID do Titular da Conta: %d\n", (banco_contas->contas+i)->ID_Usuario);
            switch((banco_contas->contas+i)->tipo_conta){
                case CORRENTE: printf("Tipo de Conta: Corrente\n"); break;
                case POUPANÇA: printf("Tipo de Conta: Poupança\n"); break;
                case MISTA: printf("Tipo de Conta: MISTA\n"); break;
            }
            long long int reais = ((banco_contas->contas+i)->saldo)/100;
            long long int centavos = ((banco_contas->contas+i)->saldo)%100;
            printf("Saldo da Conta: R$%lld.%02lld\n", reais, centavos);

            printf("\nTEM CERTEZA QUE DESEJA DELETAR ESSA CONTA?\n");
            printf("(1) - Sim; deletar e sair || (*) - Nao; cancelar e sair (Digite outra opcao)\nDigite a opcao desejada: ");
            int opcao;
            limpabuffer();
            scanf("%d", &opcao);
            if(opcao == 1){
                for(int j=i; j<((banco_contas->total_contas) - 1); j++){
                    *(banco_contas->contas+j) = *(banco_contas->contas+j+1);
                }
                if((banco_contas->total_contas) > 0){
                    (banco_contas->total_contas)--;
                }

                printf("Conta deletada. Saindo...\n");
            }
            else{
                printf("\nAcao cancelada. Saindo...\n");
            }
        }
    }

    else{
        printf("\nConta nao encontrada. Retornando...\n");
    }

    return;
}

void MostrarContas(const struct BANCO_CONTAS* banco_contas){
    if((banco_contas->total_contas) > 0){
        for(int i=0; i<(banco_contas->total_contas); i++){
            printf("\nID da Conta: %d\n", (banco_contas->contas+i)->ID_Conta);
            printf("ID do Titular da Conta: %d\n", (banco_contas->contas+i)->ID_Usuario);
            switch((banco_contas->contas+i)->tipo_conta){
                case CORRENTE: printf("Tipo de Conta: Corrente\n"); break;
                case POUPANÇA: printf("Tipo de Conta: Poupança\n"); break;
                case MISTA: printf("Tipo de Conta: MISTA\n"); break;
            }
            long long int reais = ((banco_contas->contas+i)->saldo)/100;
            long long int centavos = ((banco_contas->contas+i)->saldo)%100;
            printf("Saldo da Conta: R$%lld.%02lld\n", reais, centavos);
        }
            
    }

    else{
        printf("\nNao ha usuarios em nosso banco de dados. Retornando...\n");
    }

    return;
}