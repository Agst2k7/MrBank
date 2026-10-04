//RESPONSÁVEL POR AUTENTICAR O USUÁRIO

#include "auth.h"

#include <stdbool.h> //utilização de booleanas em C

#include "../encrypt/encryption.h"
#include "../structs/HASH.h"
#include "../structs/USER.h"
#include "../database/db.h"

// PWD = PASSWORD
bool authUser(char* username, char* pwd){
    USER user = getUser(username);
    
    if(stringToSHA256(pwd).string == user.password_hash){
        return true;
    }
    else{ return false; }
}
