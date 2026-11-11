//RESPONSÁVEL POR AUTENTICAR O USUÁRIO

#include "auth.h"



// PWD = PASSWORD
int authUser(const struct USUARIO *user, const char *pwd){
    char input_hash[65] = {0};

    stringToSHA256(pwd, input_hash);

    if(strcmp(user->hash_senha, input_hash) == 0){
        return 0;
    }
    return 1;
}

