//RESPONSÁVEL PELO 'BANCO DE DADOS'

#include "db.h"

void init_db_test(){

    
    // essa funcao serve apra criar os arquivos .dat para fazer testes
    
    FILE *file = fopen("./data/GERENTES.dat", "ab");

    GERENTE g = {1, "admin", "11111111111", "11111111111", "8c6976e5b5410415bde908bd4dee15dfb167a9c873fc4bb8a81f6f2ab448a918"};

    if(file != NULL){
        fwrite(&g, sizeof(GERENTE), 1, file);
        fclose(file);
    }

    file = fopen("./data/CLIENTES.dat", "ab");

    CLIENTE c = {1, "FULANO", "1111111111", "11111111111"};

    if(file != NULL){
        fwrite(&c, sizeof(CLIENTE), 1, file);
        fclose(file);
    }

    file = fopen("./data/CONTAS.dat", "ab");

    CONTA c2 = {1, 1, 1, 1, 500000};

    if(file != NULL){
        fwrite(&c2, sizeof(CONTA), 1, file);
        fclose(file);
    }
}

GERENTE getGerenteByUsername(char *username){
    FILE *file = fopen("./data/GERENTES.dat", "rb");

    GERENTE g;

    if(file != NULL){
        while(fread(&g, sizeof(GERENTE), 1, file) == 1){
            if(strcmp(g.nome, username) == 0){
                fclose(file);
                return g;
            }
        }
    }
    return (GERENTE){0};
};