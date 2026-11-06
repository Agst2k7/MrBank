#ifndef CLIENTE_H
#define CLIENTE_H

#define TAM_MAX_NOME 256

typedef struct{
    unsigned int ID;
    char nome[TAM_MAX_NOME];
    char cpf[11];
    char telefone[12];
} CLIENTE;

#endif