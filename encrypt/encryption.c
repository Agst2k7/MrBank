#include "encryption.h"

#include <stdio.h>
#include <string.h>
#include "sha256.h"

HASH stringToSHA256(char* str){

    HASH h;

    //implementação do SHA256
    BYTE hash[32];
    char hash_str[65];
    SHA256_CTX ctx;

    char *password = str;

    sha256_init(&ctx);
    sha256_update(&ctx, (BYTE*)password, strlen(password));
    sha256_final(&ctx, hash);

    //converter para string

    for(int i=0; i<32; ++i){
        sprintf(hash_str + (i * 2), "%02x", hash[i]);
    }
    hash_str[64] = '\0';

    strcpy(h.string, hash_str);

    return h;
};