#ifndef FILE_MANAGER_USUARIO
#define FILE_MANAGER_USUARIO

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../encrypt/encryption.h"

#include "../structs/USUARIO.h"

int init_usuarios(void);

int carregar_usuarios(struct BANCO_USUARIOS *banco);

#endif