//RESPONSÁVEL POR AUTENTICAR O USUÁRIO

#include "auth.h"



// PWD = PASSWORD
int authUser(char *username, char* pwd){

    GERENTE g = getGerenteByUsername(username);

    if(g.ID != 0 && strcmp(stringToSHA256(pwd).string, g.hash_senha) == 0){
            return 1;
    }else{
        sleep(1);
        puts("Usuário ou senha incorretos.\n");
        sleep(2);
        return 0;
    }
}

void login(int *logged){
    char username_input[256];
    char pwd_input[256];

    puts("usuario: ");
    scanf("%256s", username_input);
    clearScr();

    puts("senha: ");
    scanf("%256s", pwd_input);
    clearScr();

    *logged = authUser(username_input, pwd_input);
}
