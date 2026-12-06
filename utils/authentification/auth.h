#ifndef AUTH_H
#define AUTH_H

#include <string.h>

#include "../encrypt/encryption.h"
#include "../structs/usuario.h"
#include "../utilidades/utilidades.h"

int authUser(const struct USUARIO *user, const char *pwd);

#endif