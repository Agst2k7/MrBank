#ifndef FILE_MANAGER_MOVIMENTACOES
#define FILE_MANAGER_MOVIMENTACOES

#include <stdio.h>
#include <stdlib.h>

#include "../structs/MOVIMENTACAO.h"

int init_movimentacoes(void);

int carregar_movimentacoes(struct BANCO_MOVIMENTACOES *banco);

#endif