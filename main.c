//verifique compile.txt para compilar o programa corretamente

#include <stdio.h>

#include "./encrypt/encryption.h"
#include "./encrypt/HASH.h"

int main(){
    char s[3] = "abc";

    HASH h;
    h = stringToSHA256(s);

    printf("%s\n", h.string);
}