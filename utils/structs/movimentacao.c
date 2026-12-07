#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../utilidades/utilidades.h"
#include "usuario.h"
#include "conta.h"
#include "movimentacao.h"

#define ARQUIVO_MOVIMENTACOES "./data/banco_movimentacoes.bin"

//--------------------------------------------------------------------------------------------------------------------------------------------//

// FUNCOES AUXILIARES (USO INTERNO)

//--------------------------------------------------------------------------------------------------------------------------------------------//

static const char* NomeTipoMovimentacao(TIPO_MOVIMENTACAO tipo){
    switch(tipo){
        case PIX: return "PIX";
        case BOLETO: return "BOLETO";
        case TRANFERENCIA: return "TRANSFERENCIA";
        case DIVIDA: return "DIVIDA";
    }
    return "DESCONHECIDO";
}

static void ImprimirValor(FILE* f, const char* rotulo, long long int centavos){
    fprintf(f, "%s: R$ %lld.%02lld\n", rotulo, centavos/100, centavos%100);
}

// Imprime a conta + nome/telefone do titular. Serve para a tela (stdout) e para o arquivo .txt
static void ImprimirParte(FILE* f, const char* rotulo, int ID_Conta, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    fprintf(f, "%s: Conta %d", rotulo, ID_Conta);

    int ic = BuscaIndiceContaPorID(banco_contas, &ID_Conta);
    if(ic == -1){
        fprintf(f, " (conta inexistente)\n");
        return;
    }

    int ID_Usuario = (banco_contas->contas+ic)->ID_Usuario;
    int iu = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Usuario);
    if(iu == -1){
        fprintf(f, " | Titular ID %d (inexistente)\n", ID_Usuario);
        return;
    }

    const struct USUARIO* u = (banco_usuarios->usuario+iu);
    fprintf(f, " | Titular: %s (ID %d) | Telefone: %s\n", u->nome, u->ID, u->telefone);
}

static void ImprimirMovimentacao(FILE* f, const struct MOVIMENTACAO* m, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    fprintf(f, "ID da Movimentacao: %d\n", m->ID_Movimentacao);
    fprintf(f, "Tipo: %s\n", NomeTipoMovimentacao(m->tipo_movimentacao));
    ImprimirValor(f, "Valor", m->valor);
    ImprimirParte(f, "Origem", m->ID_ContaOrigem, banco_contas, banco_usuarios);
    ImprimirParte(f, "Destino", m->ID_ContaDestino, banco_contas, banco_usuarios);
}

// Move 'valor' (centavos) da conta de indice 'de' para a conta de indice 'para'.
// O estorno e a mesma chamada com os indices invertidos.
static void MovimentarSaldo(struct BANCO_CONTAS* banco_contas, int de, int para, long long int valor){
    (banco_contas->contas+de)->saldo -= valor;
    (banco_contas->contas+para)->saldo += valor;
}

static int LerInteiro(int* destino){
    limpabuffer();
    int LeituraValida = scanf("%d", destino);
    limpabuffer();
    limpatela();
    if(LeituraValida != 1){
        printf("Erro! Digite apenas numeros.\n");
        return 0;
    }
    return 1;
}

// Retorna 1 se leu uma conta existente; 0 se o usuario digitou um numero negativo (cancelar)
static int LerContaExistente(const char* msg, const struct BANCO_CONTAS* banco_contas, int* ID_out){
    int ID_temp;
    while(1){
        printf("%s", msg);
        if(!LerInteiro(&ID_temp)) continue;
        if(ID_temp < 0) return 0;
        if(BuscaIndiceContaPorID(banco_contas, &ID_temp) == -1){
            printf("Conta inexistente! Digite novamente.\n");
            continue;
        }
        *ID_out = ID_temp;
        return 1;
    }
}

// Retorna 1 se leu um usuario existente; 0 se o usuario digitou um numero negativo (cancelar)
static int LerUsuarioExistente(const char* msg, const struct BANCO_USUARIOS* banco_usuarios, int* ID_out){
    int ID_temp;
    while(1){
        printf("%s", msg);
        if(!LerInteiro(&ID_temp)) continue;
        if(ID_temp < 0) return 0;
        if(BuscaIndiceUsuarioPorID(banco_usuarios, &ID_temp) == -1){
            printf("Usuario inexistente! Digite novamente.\n");
            continue;
        }
        *ID_out = ID_temp;
        return 1;
    }
}

static void LerTipo(TIPO_MOVIMENTACAO* tipo){
    int tipo_temp;
    while(1){
        printf("Tipos de movimentacao disponiveis:\n(1) = PIX || (2) = BOLETO || (3) = TRANSFERENCIA || (4) = DIVIDA\nDigite o tipo de movimentacao (apenas numeros): ");
        if(!LerInteiro(&tipo_temp)) continue;
        if(tipo_temp < 1 || tipo_temp > 4){
            printf("Opcao indisponivel. Digite novamente.\n");
            continue;
        }
        *tipo = (TIPO_MOVIMENTACAO)tipo_temp;
        return;
    }
}

// Le o valor em reais e converte para centavos (para minimizar erros)
static void LerValor(long long int* centavos){
    double valor_temp;
    while(1){
        printf("Digite o valor da movimentacao (no formato RR.CC): ");
        limpabuffer();
        int LeituraValida = scanf("%lf", &valor_temp);
        limpabuffer();
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            continue;
        }

        long long int convertido = (long long int) (round(valor_temp * 100.00));
        if(convertido <= 0){
            printf("Erro! O valor deve ser maior que zero. Digite novamente.\n");
            continue;
        }

        *centavos = convertido;
        return;
    }
}

// Retorna 0 se o usuario digitou um numero negativo (cancelar)
static int LerIDMovimentacao(const char* acao, int* ID_out){
    int ID_temp;
    while(1){
        printf("Digite o ID da MOVIMENTACAO que deseja %s (apenas numeros positivos | digite um negativo para encerrar): ", acao);
        if(!LerInteiro(&ID_temp)) continue;
        if(ID_temp < 0){
            printf("Numero negativo digitado.");
            return 0;
        }
        *ID_out = ID_temp;
        return 1;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------//

// INICIALIZAR / SALVAR

//--------------------------------------------------------------------------------------------------------------------------------------------//

void Inicializar_Banco_Movimentacoes(struct BANCO_MOVIMENTACOES* banco_movimentacoes){
    if(banco_movimentacoes == NULL){
        return;
    }

    int total = 0;
    int ID_atual = 1;

    FILE* bin_banco_movimentacoes = fopen(ARQUIVO_MOVIMENTACOES, "rb");
    if(bin_banco_movimentacoes == NULL){
        int opcao = 0;
        limpatela();
        printf("ERRO AO ABRIR O BANCO DE MOVIMENTACOES!\n");
        printf("\nDeseja tentar criar o arquivo? (caso ja exista, seus dados serao apagados!)\n");
        printf("(1) - Sim || (*) - Nao [digite outra opcao]\n");
        limpabuffer();
        scanf("%d", &opcao);
        limpabuffer();

        if(opcao == 1){
            bin_banco_movimentacoes = fopen("./data/banco_movimentacoes.bin", "wb");
            if(bin_banco_movimentacoes == NULL){
                limpatela();
                printf("ERRO AO TENTAR CRIAR O BANCO DE MOVIMENTACOES!\n");
                exit(10);
            }
            else{
                if((fwrite(&(total), sizeof(int), 1, bin_banco_movimentacoes) != 1) || (fwrite(&(ID_atual), sizeof(int), 1, bin_banco_movimentacoes) != 1)){
                    limpatela();
                    printf("ERRO NA ESCRITA INICIAL DO TOTAL E ID DE MOVIMENTACOES!\n");
                    exit(12);
                }
                fclose(bin_banco_movimentacoes);
                bin_banco_movimentacoes = fopen("./data/banco_movimentacoes.bin", "rb");
            }
        }
        else{
            limpatela();
            printf("PROGRAMA ENCERRADO!\n");
            exit(11);
        }

        if(bin_banco_movimentacoes == NULL){
            limpatela();
            printf("ERRO NOVAMENTE AO ABRIR O BANCO DE MOVIMENTACOES!\n");
            exit(5);
        }
    }
    
    if((fread(&(total), sizeof(int), 1, bin_banco_movimentacoes) != 1) || (fread(&(ID_atual), sizeof(int), 1, bin_banco_movimentacoes) != 1)){
        limpatela();
        printf("ERRO NA LEITURA INICIAL DO TOTAL E ID DE MOVIMENTACOES!\n");
        exit(13);
    }

    banco_movimentacoes->tamanho_vetor = total + 5;
    banco_movimentacoes->movimentacoes = (struct MOVIMENTACAO*) malloc((banco_movimentacoes->tamanho_vetor) * sizeof(struct MOVIMENTACAO));

    if(banco_movimentacoes->movimentacoes == NULL){
        limpatela();
        printf("ERRO! NAO FOI POSSIVEL ALOCAR MEMORIA PARA MOVIMENTACOES!\n");
        exit(1);
    }

    if(bin_banco_movimentacoes != NULL){
        if(total > 0 && fread(banco_movimentacoes->movimentacoes, sizeof(struct MOVIMENTACAO), total, bin_banco_movimentacoes) != (size_t)total){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL CARREGAR A QUANTIDADE CORRETA DE MOVIMENTACOES!\n");
            exit(6);
        }
        fclose(bin_banco_movimentacoes);
    }

    banco_movimentacoes->total_movimentacoes = total;
    banco_movimentacoes->ID_atual_movimentacoes = ID_atual;

    return;
}

void Salvar_Banco_Movimentacoes(const struct BANCO_MOVIMENTACOES* banco_movimentacoes){
    FILE* bin_banco_movimentacoes = fopen(ARQUIVO_MOVIMENTACOES, "wb");
    if(bin_banco_movimentacoes == NULL){
        limpatela();
        printf("ERRO AO ABRIR O BANCO DE MOVIMENTACOES!\n");
        exit(5);
    }

    if((fwrite(&(banco_movimentacoes->total_movimentacoes), sizeof(int), 1, bin_banco_movimentacoes) != 1) || (fwrite(&(banco_movimentacoes->ID_atual_movimentacoes), sizeof(int), 1, bin_banco_movimentacoes) != 1)){
        limpatela();
        printf("ERRO NA ESCRITA FINAL DO TOTAL E ID DE MOVIMENTACOES!\n");
        exit(12);
    }

    if((banco_movimentacoes->total_movimentacoes) > 0){
        if((fwrite(banco_movimentacoes->movimentacoes, sizeof(struct MOVIMENTACAO), banco_movimentacoes->total_movimentacoes, bin_banco_movimentacoes)) != (size_t)(banco_movimentacoes->total_movimentacoes)){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL SALVAR A QUANTIDADE CORRETA DE MOVIMENTACOES!\n");
            exit(7);
        }
    }

    fclose(bin_banco_movimentacoes);
    return;
}

//--------------------------------------------------------------------------------------------------------------------------------------------//

//CRIACAO DAS FUNCOES DE BUSCA (POR ID)

//--------------------------------------------------------------------------------------------------------------------------------------------//

int BuscaIndiceMovimentacaoPorID(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const int* ID_Desejado){
    for(int i=0; i<(banco_movimentacoes->total_movimentacoes); i++){
        if(((banco_movimentacoes->movimentacoes+i)->ID_Movimentacao) == (*ID_Desejado)){
            return i;
        }
    }

    return -1;
}

//--------------------------------------------------------------------------------------------------------------------------------------------//

// CRUD MOVIMENTACAO

//--------------------------------------------------------------------------------------------------------------------------------------------//

void CadastrarMovimentacao(struct BANCO_MOVIMENTACOES* banco_movimentacoes, struct BANCO_CONTAS* banco_contas){
    limpatela();
    if((banco_contas->total_contas) < 2){
        printf("Sao necessarias pelo menos 2 contas registradas para criar uma movimentacao.");
        aperteENTER();
        return;
    }

    // Monta tudo em uma struct temporaria; so grava no banco se tudo for valido
    struct MOVIMENTACAO nova = {0};

    if(!LerContaExistente("Digite o ID da conta de ORIGEM (apenas numeros | digite um negativo para cancelar): ", banco_contas, &nova.ID_ContaOrigem)){
        printf("Operacao cancelada.");
        aperteENTER();
        return;
    }

    while(1){
        if(!LerContaExistente("Digite o ID da conta de DESTINO (apenas numeros | digite um negativo para cancelar): ", banco_contas, &nova.ID_ContaDestino)){
            printf("Operacao cancelada.");
            aperteENTER();
            return;
        }
        if(nova.ID_ContaDestino == nova.ID_ContaOrigem){
            printf("Origem e destino devem ser contas diferentes. Digite novamente.\n");
            continue;
        }
        break;
    }

    LerTipo(&nova.tipo_movimentacao);
    LerValor(&nova.valor);

    int indice_origem = BuscaIndiceContaPorID(banco_contas, &nova.ID_ContaOrigem);
    int indice_destino = BuscaIndiceContaPorID(banco_contas, &nova.ID_ContaDestino);

    if(((banco_contas->contas+indice_origem)->saldo) < nova.valor){
        limpatela();
        printf("Saldo insuficiente na conta de origem (ID %d). Movimentacao nao registrada.\n", nova.ID_ContaOrigem);
        ImprimirValor(stdout, "Saldo disponivel", (banco_contas->contas+indice_origem)->saldo);
        aperteENTER();
        return;
    }

    // Tudo valido: atribui o ID atual e o incrementa, grava a movimentacao e atualiza os saldos
    nova.ID_Movimentacao = banco_movimentacoes->ID_atual_movimentacoes;
    (banco_movimentacoes->ID_atual_movimentacoes)++;

    int i = banco_movimentacoes->total_movimentacoes;
    *(banco_movimentacoes->movimentacoes+i) = nova;
    (banco_movimentacoes->total_movimentacoes)++;

    MovimentarSaldo(banco_contas, indice_origem, indice_destino, nova.valor);

    if((banco_movimentacoes->total_movimentacoes) == (banco_movimentacoes->tamanho_vetor)){
        struct MOVIMENTACAO* ponteiro_temp = (struct MOVIMENTACAO*) realloc(banco_movimentacoes->movimentacoes, ((banco_movimentacoes->tamanho_vetor)+5) * sizeof(struct MOVIMENTACAO));

        if(ponteiro_temp == NULL){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL AUMENTAR O NUMERO DE MOVIMENTACOES!\n");
            exit(2);
        }
        else{
            banco_movimentacoes->movimentacoes = ponteiro_temp;
            banco_movimentacoes->tamanho_vetor += 5;
        }
    }

    limpatela();
    printf("Movimentacao registrada com sucesso! (ID %d)\n", nova.ID_Movimentacao);
    aperteENTER();
    return;
}

void ConsultarMovimentacao(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_movimentacoes->total_movimentacoes) == 0){
        printf("Nao ha movimentacoes registradas.");
        aperteENTER();
        return;
    }

    int ID_Desejado;
    if(!LerIDMovimentacao("CONSULTAR", &ID_Desejado)){
        aperteENTER();
        return;
    }

    // Verifica se esse ID existe no vetor e pega o indice da movimentacao que o possui; A função retorna -1 caso o ID não seja encontrado
    int i = BuscaIndiceMovimentacaoPorID(banco_movimentacoes, &ID_Desejado);
    limpatela();
    if(i != -1){
        ImprimirMovimentacao(stdout, (banco_movimentacoes->movimentacoes+i), banco_contas, banco_usuarios);
    }
    else{
        printf("Movimentacao nao encontrada.");
    }

    aperteENTER();
    return;
}

void AlterarMovimentacao(struct BANCO_MOVIMENTACOES* banco_movimentacoes, struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_movimentacoes->total_movimentacoes) == 0){
        printf("Nao ha movimentacoes registradas.");
        aperteENTER();
        return;
    }

    int ID_Desejado;
    if(!LerIDMovimentacao("ALTERAR", &ID_Desejado)){
        aperteENTER();
        return;
    }

    int i = BuscaIndiceMovimentacaoPorID(banco_movimentacoes, &ID_Desejado);
    if(i == -1){
        limpatela();
        printf("Movimentacao nao encontrada.");
        aperteENTER();
        return;
    }

    // Edita uma COPIA; so mexe no banco e nos saldos se o usuario escolher "Salvar" e tudo for valido
    const struct MOVIMENTACAO antiga = *(banco_movimentacoes->movimentacoes+i);
    struct MOVIMENTACAO nova = antiga;

    int opcao;
    int salvar = 0;
    int ID_temp;
    do{
        limpatela();
        printf("Dados da Movimentacao de ID < %d > (alteracoes ainda NAO salvas) -\n", nova.ID_Movimentacao);
        ImprimirMovimentacao(stdout, &nova, banco_contas, banco_usuarios);

        printf("\nCampos disponiveis para alteracao:\n");
        printf("(1) - Conta de Origem || (2) - Conta de Destino || (3) - Valor || (4) - Tipo || (5) - SALVAR alteracoes || (*) - Cancelar e sair (Digite outra opcao)\nDigite a opcao desejada: ");
        limpabuffer();
        if(scanf("%d", &opcao) != 1){
            opcao = 0;
        }
        limpabuffer();
        limpatela();

        switch(opcao){
            case 1:
            if(LerContaExistente("Digite o novo ID da conta de ORIGEM (negativo para cancelar): ", banco_contas, &ID_temp)){
                nova.ID_ContaOrigem = ID_temp;
            }
            break;

            case 2:
            if(LerContaExistente("Digite o novo ID da conta de DESTINO (negativo para cancelar): ", banco_contas, &ID_temp)){
                nova.ID_ContaDestino = ID_temp;
            }
            break;

            case 3:
            LerValor(&nova.valor);
            break;

            case 4:
            LerTipo(&nova.tipo_movimentacao);
            break;

            case 5:
            salvar = 1;
            break;

            default:
            break;
        }
    } while(opcao >= 1 && opcao <= 4);

    if(!salvar){
        limpatela();
        printf("Alteracao cancelada. Nada foi modificado.");
        aperteENTER();
        return;
    }

    limpatela();

    if(nova.ID_ContaOrigem == nova.ID_ContaDestino){
        printf("Origem e destino devem ser contas diferentes. Nada foi modificado.");
        aperteENTER();
        return;
    }

    int origem_antiga = BuscaIndiceContaPorID(banco_contas, &antiga.ID_ContaOrigem);
    int destino_antigo = BuscaIndiceContaPorID(banco_contas, &antiga.ID_ContaDestino);
    int origem_nova = BuscaIndiceContaPorID(banco_contas, &nova.ID_ContaOrigem);
    int destino_novo = BuscaIndiceContaPorID(banco_contas, &nova.ID_ContaDestino);

    if(origem_antiga == -1 || destino_antigo == -1 || origem_nova == -1 || destino_novo == -1){
        printf("Inconsistencia: alguma das contas envolvidas nao existe mais. Nada foi modificado.");
        aperteENTER();
        return;
    }

    // 1) o destino antigo precisa ter saldo para devolver o valor antigo
    if(((banco_contas->contas+destino_antigo)->saldo) < antiga.valor){
        printf("Nao e possivel alterar: a conta de destino original (ID %d) nao possui saldo suficiente para estornar a movimentacao antiga. Nada foi modificado.", antiga.ID_ContaDestino);
        aperteENTER();
        return;
    }

    // 2) estorna a movimentacao antiga
    MovimentarSaldo(banco_contas, destino_antigo, origem_antiga, antiga.valor);

    // 3) confere se a nova origem consegue pagar o novo valor (ja considerando o estorno)
    if(((banco_contas->contas+origem_nova)->saldo) < nova.valor){
        MovimentarSaldo(banco_contas, origem_antiga, destino_antigo, antiga.valor); // desfaz o estorno
        printf("Saldo insuficiente na conta de origem (ID %d) para a nova movimentacao. Nada foi modificado.", nova.ID_ContaOrigem);
        aperteENTER();
        return;
    }

    // 4) aplica a nova movimentacao
    MovimentarSaldo(banco_contas, origem_nova, destino_novo, nova.valor);
    *(banco_movimentacoes->movimentacoes+i) = nova;

    printf("Movimentacao alterada e saldos atualizados.");
    aperteENTER();
    return;
}

void DeletarMovimentacao(struct BANCO_MOVIMENTACOES* banco_movimentacoes, struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_movimentacoes->total_movimentacoes) == 0){
        printf("Nao ha movimentacoes registradas.");
        aperteENTER();
        return;
    }

    int ID_Desejado;
    if(!LerIDMovimentacao("DELETAR", &ID_Desejado)){
        aperteENTER();
        return;
    }

    int i = BuscaIndiceMovimentacaoPorID(banco_movimentacoes, &ID_Desejado);
    if(i == -1){
        limpatela();
        printf("Movimentacao nao encontrada.");
        aperteENTER();
        return;
    }

    const struct MOVIMENTACAO* mov = (banco_movimentacoes->movimentacoes+i);
    int indice_origem = BuscaIndiceContaPorID(banco_contas, &(mov->ID_ContaOrigem));
    int indice_destino = BuscaIndiceContaPorID(banco_contas, &(mov->ID_ContaDestino));

    limpatela();
    printf("Dados da Movimentacao de ID < %d > -\n", mov->ID_Movimentacao);
    ImprimirMovimentacao(stdout, mov, banco_contas, banco_usuarios);

    if(indice_origem == -1 || indice_destino == -1){
        printf("\nInconsistencia: alguma das contas envolvidas nao existe mais. Nao e possivel estornar.");
        aperteENTER();
        return;
    }

    if(((banco_contas->contas+indice_destino)->saldo) < mov->valor){
        printf("\nNao e possivel deletar: a conta de destino (ID %d) nao possui saldo suficiente para estornar o valor.", mov->ID_ContaDestino);
        aperteENTER();
        return;
    }

    printf("\nTEM CERTEZA QUE DESEJA DELETAR ESSA MOVIMENTACAO?\n");
    printf("O valor sera ESTORNADO: devolvido a conta de origem e retirado da conta de destino.\n");
    printf("(1) - Sim; deletar e sair || (*) - Nao; cancelar e sair (Digite outra opcao)\nDigite a opcao desejada: ");
    int opcao;
    limpabuffer();
    if(scanf("%d", &opcao) != 1){
        opcao = 0;
    }
    limpabuffer();
    limpatela();

    if(opcao == 1){
        MovimentarSaldo(banco_contas, indice_destino, indice_origem, mov->valor);

        for(int j=i; j<((banco_movimentacoes->total_movimentacoes) - 1); j++){
            *(banco_movimentacoes->movimentacoes+j) = *(banco_movimentacoes->movimentacoes+j+1);
        }
        if((banco_movimentacoes->total_movimentacoes) > 0){
            (banco_movimentacoes->total_movimentacoes)--;
        }

        int espacos_vazios = ((banco_movimentacoes->tamanho_vetor) - (banco_movimentacoes->total_movimentacoes));
        if(espacos_vazios > 5){
            struct MOVIMENTACAO* ponteiro_temp = (struct MOVIMENTACAO*) realloc(banco_movimentacoes->movimentacoes, ((banco_movimentacoes->total_movimentacoes)+5) * sizeof(struct MOVIMENTACAO));

            if(ponteiro_temp == NULL){
                limpatela();
                printf("ERRO! NAO FOI POSSIVEL REALOCAR O BANCO DE MOVIMENTACOES!\n");
                exit(3);
            }
            else{
                banco_movimentacoes->movimentacoes = ponteiro_temp;
                banco_movimentacoes->tamanho_vetor = ((banco_movimentacoes->total_movimentacoes) + 5);
            }
        }

        printf("Movimentacao deletada e saldos estornados.");
    }
    else{
        printf("Acao cancelada.");
    }

    aperteENTER();
    return;
}

void MostrarMovimentacoes(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_movimentacoes->total_movimentacoes) > 0){
        for(int i=0; i<(banco_movimentacoes->total_movimentacoes); i++){
            ImprimirMovimentacao(stdout, (banco_movimentacoes->movimentacoes+i), banco_contas, banco_usuarios);
            printf("\n");
        }
    }
    else{
        printf("Nao ha movimentacoes em nosso banco de dados.");
    }

    aperteENTER();
    return;
}

//--------------------------------------------------------------------------------------------------------------------------------------------//

// RELATORIOS (TELA E ARQUIVO .TXT)

//--------------------------------------------------------------------------------------------------------------------------------------------//

static int ContaPertenceAoUsuario(const struct BANCO_CONTAS* banco_contas, int ID_Conta, int ID_Usuario){
    int ic = BuscaIndiceContaPorID(banco_contas, &ID_Conta);
    return (ic != -1 && (banco_contas->contas+ic)->ID_Usuario == ID_Usuario);
}

// filtro: 1 = conta (origem ou destino) | 2 = usuario titular (da origem ou do destino) | 3 = tipo de movimentacao
static int CorrespondeFiltro(const struct MOVIMENTACAO* m, const struct BANCO_CONTAS* banco_contas, int filtro, int valor_filtro){
    switch(filtro){
        case 1: return (m->ID_ContaOrigem == valor_filtro || m->ID_ContaDestino == valor_filtro);
        case 2: return (ContaPertenceAoUsuario(banco_contas, m->ID_ContaOrigem, valor_filtro) || ContaPertenceAoUsuario(banco_contas, m->ID_ContaDestino, valor_filtro));
        case 3: return ((int)m->tipo_movimentacao == valor_filtro);
    }
    return 0;
}

// Escreve o relatorio em qualquer FILE* (stdout para a tela, ou um arquivo .txt)
static void EscreverRelatorio(FILE* f, const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios, int filtro, int valor_filtro){
    fprintf(f, "===== RELATORIO DE MOVIMENTACOES =====\n");
    switch(filtro){
        case 1: fprintf(f, "Filtro: Conta de ID %d (como origem ou destino)\n", valor_filtro); break;
        case 2: fprintf(f, "Filtro: Usuario de ID %d (titular da conta de origem ou destino)\n", valor_filtro); break;
        case 3: fprintf(f, "Filtro: Tipo %s\n", NomeTipoMovimentacao((TIPO_MOVIMENTACAO)valor_filtro)); break;
    }
    fprintf(f, "======================================\n\n");

    int encontradas = 0;
    long long int soma = 0;

    for(int i=0; i<(banco_movimentacoes->total_movimentacoes); i++){
        const struct MOVIMENTACAO* m = (banco_movimentacoes->movimentacoes+i);
        if(!CorrespondeFiltro(m, banco_contas, filtro, valor_filtro)){
            continue;
        }
        ImprimirMovimentacao(f, m, banco_contas, banco_usuarios);
        fprintf(f, "\n");
        encontradas++;
        soma += m->valor;
    }

    if(encontradas == 0){
        fprintf(f, "Nenhuma movimentacao encontrada para o filtro selecionado.\n");
    }
    else{
        fprintf(f, "Total de movimentacoes: %d\n", encontradas);
        ImprimirValor(f, "Soma dos valores", soma);
    }
}

void RelatorioMovimentacoes(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_movimentacoes->total_movimentacoes) == 0){
        printf("Nao ha movimentacoes registradas.");
        aperteENTER();
        return;
    }

    int filtro;
    int valor_filtro = 0;
    TIPO_MOVIMENTACAO tipo_temp = PIX;

    printf("Filtros disponiveis para o relatorio:\n");
    printf("(1) - Conta (origem ou destino) || (2) - Usuario titular || (3) - Tipo de movimentacao || (*) - Cancelar (Digite outra opcao)\nDigite a opcao desejada: ");
    limpabuffer();
    if(scanf("%d", &filtro) != 1){
        filtro = 0;
    }
    limpabuffer();
    limpatela();

    switch(filtro){
        case 1:
        if(!LerContaExistente("Digite o ID da CONTA (negativo para cancelar): ", banco_contas, &valor_filtro)){
            filtro = 0;
        }
        break;

        case 2:
        if(!LerUsuarioExistente("Digite o ID do USUARIO (negativo para cancelar): ", banco_usuarios, &valor_filtro)){
            filtro = 0;
        }
        break;

        case 3:
        LerTipo(&tipo_temp);
        valor_filtro = (int)tipo_temp;
        break;

        default:
        filtro = 0;
        break;
    }

    if(filtro == 0){
        limpatela();
        printf("Operacao cancelada.");
        aperteENTER();
        return;
    }

    // Relatorio na tela
    limpatela();
    EscreverRelatorio(stdout, banco_movimentacoes, banco_contas, banco_usuarios, filtro, valor_filtro);

    // Relatorio em arquivo .txt
    printf("\nDeseja salvar este relatorio em um arquivo .txt?\n(1) - Sim || (*) - Nao (Digite outra opcao)\nDigite a opcao desejada: ");
    int salvar = 0;
    limpabuffer();
    if(scanf("%d", &salvar) != 1){
        salvar = 0;
    }
    limpabuffer();
    if(salvar == 1){
        const char* nomes_filtro[] = {"", "conta", "usuario", "tipo"};
        char caminho[128];
        snprintf(caminho, sizeof(caminho), "./data/relatorio_movimentacoes_%s_%d.txt", nomes_filtro[filtro], valor_filtro);

        FILE* arquivo = fopen(caminho, "w");
        if(arquivo == NULL){
            printf("\nERRO! Nao foi possivel criar o arquivo %s\n", caminho);
        }
        else{
            EscreverRelatorio(arquivo, banco_movimentacoes, banco_contas, banco_usuarios, filtro, valor_filtro);
            fclose(arquivo);
            printf("\nRelatorio salvo em: %s\n", caminho);
        }
    }

    aperteENTER();
    return;
}
