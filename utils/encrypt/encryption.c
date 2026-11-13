#include "encryption.h"

#include <stdio.h>
#include <string.h>
#include "sha256.h"
#include "hash.h"

void stringToSHA256(const char *input, unsigned char *result) {

    BYTE hash[32];
    SHA256_CTX ctx;

    sha256_init(&ctx);
    sha256_update(&ctx, (BYTE*)input, strlen(input));
    sha256_final(&ctx, hash);

    memcpy(result, hash, 32);
}

void generateSalt(unsigned char *salt){
    for (int i = 0; i < SALT_SIZE; ++i) {
        salt[i] = rand() % 256;
    }
}

void stringToSHA256_SALT(const char *input, const unsigned char *salt, unsigned char *result){

    SHA256_CTX ctx;

    size_t input_len = strlen(input);
    BYTE temp_str[input_len + SALT_SIZE];

    size_t i;

    memcpy(temp_str, input, input_len);
    memcpy(temp_str + input_len, salt, SALT_SIZE);

    sha256_init(&ctx);
    sha256_update(&ctx, temp_str, input_len + SALT_SIZE);
    sha256_final(&ctx, result);
}