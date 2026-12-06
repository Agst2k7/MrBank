#ifndef AUTH_H
#define AUTH_H

#include <string.h>
#include <stdio.h>

#include "../encrypt/encryption.h"
#include "../structs/usuario.h"
#include "../utilidades/utilidades.h"
#include "../CLI/CLI.h"

int authUser(const struct USUARIO *user, const char *pwd);

struct USUARIO* findUserToLogin(
    struct BANCO_USUARIOS *banco,
    char *username,
    int *id
);

int login(
    struct BANCO_USUARIOS *banco
);

#endif