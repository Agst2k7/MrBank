//RESPONSÁVEL POR AUTENTICAR O USUÁRIO

#include "auth.h"



// PWD = PASSWORD
int authUser(char *username, char* pwd){
    GERENTE g = getGerenteByUsername(username);

    if(g.ID != 0){
        if(strcmp(stringToSHA256(pwd).string, g.hash_senha) == 0){
            return 1;
        }
    }else{
        puts("Usuário ou senha incorretos.\n");
        return 0;
    }
}
