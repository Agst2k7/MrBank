#ifndef AUTH_H
#define AUTH_H

#include <stdbool.h> //utilização de booleanas em C

#include "../encrypt/encryption.h"
#include "../structs/HASH.h"
#include "../structs/GERENTE.h"

#include "../database/db.h"

int authUser(GERENTE *gerente, char *pwd);

#endif