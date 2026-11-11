#ifndef FILE_MANAGER_CONTAS
#define FILE_MANAGER_CONTAS

#include <stdio.h>
#include <stdlib.h>

#include "../structs/CONTA.h"

int init_contas(void);

int carregar_contas(struct BANCO_CONTAS *banco);

#endif