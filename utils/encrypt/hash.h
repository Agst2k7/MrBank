#ifndef HASH_H
#define HASH_H

//esse modulo deixa a struct HASH visivel para todos arquivos que usarem: #include "HASH.h"


#define SALT_SIZE 16
#define HASH_SIZE 32

struct Hash {
    unsigned char hash[HASH_SIZE];
    unsigned char salt[SALT_SIZE];
};

#endif