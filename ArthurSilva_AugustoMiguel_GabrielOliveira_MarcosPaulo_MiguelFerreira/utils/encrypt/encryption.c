#include "encryption.h"

#include <stdio.h>
#include <string.h>
#include "sha256.h"

void stringToSHA256(const char *input, char *result) {

    BYTE hash[32];
    SHA256_CTX ctx;

    sha256_init(&ctx);
    sha256_update(&ctx, (BYTE*)input, strlen(input));
    sha256_final(&ctx, hash);

    for (int i = 0; i < 32; i++) {
        sprintf(&result[i * 2], "%02x", hash[i]);
    }

    result[64] = '\0';
}