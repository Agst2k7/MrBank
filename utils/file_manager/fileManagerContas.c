#include "./fileManagerContas.h"

int init_contas(void){
    FILE *file = fopen("./data/CONTAS.dat", "wb");

    if(file == NULL){
        goto error;
    }
    
    struct CONTA conta = {0};

    conta.ID_Conta = 1;
    conta.ID_Usuario = 1;
    
    if(fwrite(&conta, sizeof(conta), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct CONTA conta2 = {0};

    conta2.ID_Conta = 2;
    conta2.ID_Usuario = 2;
    conta2.saldo = 500000000;
    conta2.tipo_conta = 4;

    if(fwrite(&conta2, sizeof(conta2), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct CONTA conta3 = {0};

    conta3.ID_Conta = 3;
    conta3.ID_Usuario = 3;
    conta3.saldo = 102500000;
    conta3.tipo_conta = 2;

    if(fwrite(&conta3, sizeof(conta3), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct CONTA conta4 = {0};

    conta4.ID_Conta = 4;
    conta4.ID_Usuario = 4;
    conta4.saldo = 2302500000;
    conta4.tipo_conta = 3;

    if(fwrite(&conta4, sizeof(conta4), 1, file) != 1){
        fclose(file);
        goto error;
    }

    fclose(file);

    return 0;

    error:{
        puts("Erro -> init_contas(void)\n");
        return 1;
    }
}

int carregar_contas(struct BANCO_CONTAS *banco){
    FILE *file = fopen("./data/CONTAS.dat", "rb");

    if(file == NULL){
        goto error;
    }
    int index = 0;
    while(index < MAX_CONTAS &&
      fread(&banco->contas[index], sizeof(struct CONTA), 1, file) == 1)
    {
        ++index;
    }

    banco->ID_atual_contas = index+1;
    banco->total_contas =index;

    fclose(file);
    return 0;

    error:{
        puts("Error -> carregar_contas(struct BANCO_CONTAS banco)\n");
        return 1;
    }
}

