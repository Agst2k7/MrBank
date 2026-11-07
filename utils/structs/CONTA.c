#include <stdio.h>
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
    int indice;
    for(int i=0; i<(banco_contas->total_contas); i++){
        if(((banco_contas->contas+i)->ID_Conta) == (*ID_Desejado)){
            indice = i;
            return indice;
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