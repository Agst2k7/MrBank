#ifndef AUTH_H
#define AUTH_H

#include "../encrypt/encryption.h"
#include "../structs/HASH.h"
#include "../structs/GERENTE.h"

#include "../database/db.h"
#include "../front/CLI.h"

#include <unistd.h>

int authUser(char *username, char *pwd);

void login(int *logged);

#endif