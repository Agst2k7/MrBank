#ifndef AUTH_H
#define AUTH_H

#include "../utils/encrypt/encryption.h"
#include "../utils/structs/USUARIO.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

int authUser(const struct USUARIO *user, const char *pwd);

void login(int *logged);

#endif