//RESPONSÁVEL POR AUTENTICAR O USUÁRIO

#include "auth.h"


// PWD = PASSWORD
int authUser(const struct USUARIO *user, const char *pwd_input){
    unsigned char result[32];
    stringToSHA256_SALT(pwd_input, user->hash_pwd.salt, result);

    return !memcmp(user->hash_pwd.hash, result, 32);
}

