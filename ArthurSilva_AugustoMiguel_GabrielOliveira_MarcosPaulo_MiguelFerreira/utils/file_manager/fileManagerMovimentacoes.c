#include "./fileManagerMovimentacoes.h"

int init_movimentacoes(void){
    FILE *file = fopen("./data/MOVIMENTACOES.dat", "wb");

    if(file == NULL){
        goto error;
    }

    struct MOVIMENTACAO mov = {0};
    mov.ID_ContaDestino = 2;
    mov.ID_ContaOrigem = 3;
    mov.ID_Movimentacao = 1;
    mov.valor = 200000;
    mov.tipo_movimentacao = 1;

    if(fwrite(&mov, sizeof(mov), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct MOVIMENTACAO mov2 = {0};
    mov2.ID_ContaDestino = 3;
    mov2.ID_ContaOrigem = 2;
    mov2.ID_Movimentacao = 2;
    mov2.valor = 100000;
    mov2.tipo_movimentacao = 2;

    if(fwrite(&mov2, sizeof(mov2), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct MOVIMENTACAO mov3 = {0};
    mov3.ID_ContaDestino = 4;
    mov3.ID_ContaOrigem = 2;
    mov3.ID_Movimentacao = 3;
    mov3.valor = 1000000;
    mov3.tipo_movimentacao = 1;

    if(fwrite(&mov3, sizeof(mov3), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct MOVIMENTACAO mov4 = {0};
    mov4.ID_ContaDestino = 3;
    mov4.ID_ContaOrigem = 4;
    mov4.ID_Movimentacao = 4;
    mov4.valor = 10000;
    mov4.tipo_movimentacao = 4;

    if(fwrite(&mov4, sizeof(mov4), 1, file) != 1){
        fclose(file);
        goto error;
    }

    fclose(file);

    return 0;

    error:{
        puts("erro -> init_clientes(void)\n");
        return 1;
    }
}

int carregar_movimentacoes(struct BANCO_MOVIMENTACOES *banco){
    FILE *file = fopen("./data/MOVIMENTACOES.dat", "rb");

    if(file == NULL){
        goto error;
    }
    int index = 0;
    while(index < MAX_MOVIMENTACOES &&
      fread(&banco->movimentacoes[index], sizeof(struct MOVIMENTACAO), 1, file) == 1)
    {
        ++index;
    }
    banco->ID_atual_movimentacoes = index+1;
    banco->total_movimentacoes = index;

    fclose(file);

    return 0;

    error:{
        puts("Error -> carregar_movimentacoes(struct BANCO_MOVIMENTACOES banco)\n");
        return 1;
    }
}
