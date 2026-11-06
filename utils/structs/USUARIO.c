#include "USUARIO.h"

int BuscaIndiceUsuarioPorID(const USUARIO* pUsuario, const int* ID, const int* nElementos){
    int indice;
    for(int i=0; i<(*nElementos); i++){
        if(((pUsuario+i)->ID) == (*ID)){
            indice = i;
            return indice;
        }
    }
    return 0;
}