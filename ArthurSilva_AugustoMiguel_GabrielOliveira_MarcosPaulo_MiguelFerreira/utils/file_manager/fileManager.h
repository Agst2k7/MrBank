#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../structs/CONTA.h"
#include "../structs/USUARIO.h"
#include "../encrypt/encryption.h"


int createVault(void); //adiciona o admin padrao no vault.

int searchAdmin(const char *username, int *index_result);

int getAdminByIndex(struct USUARIO *user, const int index);

#endif