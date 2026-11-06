#include "USUARIO.h"

int BuscaIndiceUsuarioPorID(const BANCO_USUARIOS* banco_usuarios, const int* ID){
    int indice;
    for(int i=0; i<(banco_usuarios->totalusuarios); i++){
        if((banco_usuarios->usuario+i)->ID == (*ID)){
            indice = i;
            return indice;
        }
    }
    return 0;
}