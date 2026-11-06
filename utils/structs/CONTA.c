#include "CONTA.h"

int BuscaIndiceContaPorID(const CONTA* pCONTA, const int* ID, const int* nElementos){
    int indice;
    for(int i=0; i<(*nElementos); i++){
        if(((pCONTA+i)->ID_Conta) == (*ID)){
            indice = i;
            return indice;
        }
    }
    return 0;
}