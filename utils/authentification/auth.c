
#include "auth.h"

// PWD = PASSWORD
int authUser(const struct USUARIO *user, const char *pwd_input){
    unsigned char result[32];

    stringToSHA256_SALT(pwd_input, user->hash_pwd.salt, result);

    return !memcmp(user->hash_pwd.hash, result, 32);
}

struct USUARIO* findUserToLogin(
    struct BANCO_USUARIOS *banco,
    char *username,
    int *id
)
{
    for(size_t i = 0; i < banco->total_usuarios; ++i){
        if(
            !strcmp(username, banco->usuario[i].nome) &&
            *id == banco->usuario[i].ID
        ){
            return &banco->usuario[i];
        }
    }

    return NULL;
}

int login(struct BANCO_USUARIOS *banco)
{
    char input_username[256];
    char input_pwd[1000];
    int input_ID;

    clearScr();
    puts("Username:");
    scanf("%255s", input_username);

    clearScr();
    puts("ID:");
    scanf("%d", &input_ID);

    limpabuffer();

    clearScr();
    puts("Senha:"BG_WHITE WHITE);
    scanf("%999s", input_pwd);
    puts(RESET);
    clearScr();

    struct USUARIO *selected_user = findUserToLogin(banco, input_username, &input_ID);

    if(selected_user == NULL){
        return 0;
    }

    return authUser(selected_user, input_pwd);
}
