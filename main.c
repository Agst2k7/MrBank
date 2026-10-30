//verifique compile.txt para compilar o programa corretamente

#include <stdio.h>

#include "./database/db.h"
#include "./authentification/auth.h"

int main(){

    char username[] = {"carlos"};

    GERENTE g = getGerenteByUsername(username);

    char input[] = {"admidn"};

    int ok = authUser(g.nome, input);

    if(ok == 1){
        puts("APROVADO!\n");
    } else{
        puts("ACESSO NEGADO!\n");
    }

      
}