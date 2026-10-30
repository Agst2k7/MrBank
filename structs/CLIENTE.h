#ifndef CLIENTE_H
#define CLIENTE_H

typedef struct{
    unsigned int ID;
    char nome[256];
    char cpf[12];
    char telefone[12];
} CLIENTE;

#endif