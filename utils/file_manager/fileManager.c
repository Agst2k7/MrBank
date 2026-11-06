#include "./fileManager.h"

int createVault(void){
    FILE *file = fopen("./data/vault.dat", "wb");

    if(file == NULL){
        goto error;
    }

    CONTA conta = {0};
    conta.ID_conta = 1;
    conta.ID_cliente = 1;
    conta.saldo = 0;
    conta.isAdmin = 1;

    

    error:{
        puts("Erro ao criar o vault\n");
        return 1;
    }
}