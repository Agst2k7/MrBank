#include "./fileManager.h"

int createVault(void){

    struct USUARIO user = {0};
    
    user.ID = 1;
    user.isAdmin = 1;
    strcpy(user.nome, "admin");
    
    char temp1[] = "admin";
    char temp2[65] = {0};

    stringToSHA256(temp1, temp2);
    strcpy(user.hash_senha, temp2);

    FILE *file = fopen("./data/USUARIOS.dat", "wb");

    if(file == NULL){
        goto error;
    }

    if(fwrite(&user, sizeof(user), 1, file) != 1){
        fclose(file);
        goto error;
    }

    fclose(file);
    file = NULL;

    struct CONTA conta = {0};

    conta.ID_Conta = 1;
    conta.ID_Usuario = 1;

    file = fopen("./data/CONTAS.dat", "wb");

    if(file == NULL){
        goto error;
    }

    if(fwrite(&conta, sizeof(conta), 1, file) != 1){
        fclose(file);
        goto error;
    }

    fclose(file);

    return 0;

    error: {
        puts("Erro ao criar o vault\n");
        return 1;
    }
}


int searchAdmin(const char *username, int *index_result){
    FILE *file = fopen("./data/USUARIOS.dat", "rb");

    if(file == NULL){
        goto error;
    }

    *index_result = -1;

    struct USUARIO user = {0};
    int count = 0;

    while(fread(&user, sizeof(user), 1, file) == 1){
        if(strcmp(username, user.nome) == 0 && user.isAdmin == 1){
            *index_result = count;
            fclose(file);
            return 0;
        }
        ++count;
    }
    fclose(file);
    return 1;

    error: {
        puts("Erro ao buscar admin por username\n");
        return 1;
    }
}

int getAdminByIndex(struct USUARIO *user, const int index){
    FILE *file = fopen("./data/USUARIOS.dat", "rb");

    if(file == NULL){
        goto error;
    }

    for(int i=0; i<=index; ++i){
        fread(user, sizeof(struct USUARIO), 1, file);
    }
    return 0;

    error: {
        puts("Erro ao buscar admin por index\n");
        return 1;
    }
}