#include "./fileManagerUsuarios.h"

int init_usuarios(void){
    struct USUARIO user = {0};
    
    user.ID = 1;
    user.isAdmin = 1;
    strcpy(user.nome, "admin");
    
    char temp1[] = "admin";
    char temp2[65] = {0};

    stringToSHA256(temp1, temp2);
    strcpy(user.hash_senha, temp2);
    strcpy(user.telefone, "00000000000");
    strcpy(user.cpf, "00000000000");

    FILE *file = fopen("./data/USUARIOS.dat", "wb");

    if(file == NULL){
        goto error;
    }

    if(fwrite(&user, sizeof(user), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct USUARIO user2 = {0};

    strcpy(user2.nome, "Manuel Bluepen");
    user2.ID = 2;
    user2.isAdmin = 0;
    strcpy(user2.telefone, "553440028922");
    strcpy(user2.cpf, "17621647019");

    if(fwrite(&user2, sizeof(user2), 1, file) != 1){
        fclose(file);
        goto error;
    }
    
    struct USUARIO user3 = {0};

    strcpy(user3.nome, "Cristiano Ronaldo");
    user3.ID = 3;
    user3.isAdmin = 0;
    strcpy(user3.telefone, "553467676767");
    strcpy(user3.cpf, "51427771073");

    if(fwrite(&user3, sizeof(user3), 1, file) != 1){
        fclose(file);
        goto error;
    }

    struct USUARIO user4 = {0};

    strcpy(user4.nome, "Isaac Newton");
    user4.ID = 4;
    user4.isAdmin = 0;
    strcpy(user4.cpf, "44055591047");
    strcpy(user4.telefone, "551250502020");

    if(fwrite(&user4, sizeof(user4), 1, file) != 1){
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

int carregar_usuarios(struct BANCO_USUARIOS *banco){
    FILE *file = fopen("./data/USUARIOS.dat", "rb");

    if(file == NULL){
        goto error;
    }
    int index = 0;
    while(index < MAX_USUARIOS &&
      fread(&banco->usuario[index], sizeof(struct USUARIO), 1, file) == 1)
    {
        ++index;
    }

    banco->ID_atual_usuarios = index+1;
    banco->total_usuarios = index;

    fclose(file);

    return 0;

    error:{
        puts("Error -> carregar_usuarios(struct BANCO_USUARIOS banco)\n");
        return 1;
    }
}
