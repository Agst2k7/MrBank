#include "CONTA.h"

int BuscaIndiceContaPorID(const struct BANCO_CONTAS* banco_contas, const int* ID){
    int indice;
    for(int i=0; i<(banco_contas->total_contas); i++){
        if(((banco_contas->contas+i)->ID_Conta) == (*ID)){
            indice = i;
            return indice;
        }
    }
    return -1;
}