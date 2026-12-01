#ifndef AUTH_H
#define AUTH_H

#include "../encrypt/encryption.h"
#include "../structs/usuario.h"

int authUser(const struct USUARIO *user, const char *pwd);

#endif