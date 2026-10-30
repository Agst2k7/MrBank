#ifndef GERENTE_H
#define GERENTE_H

typedef struct{
    unsigned int ID;
    char nome[256];
    char cpf[12];
    char telefone[12];
    char hash_senha[65];
} GERENTE;

#endif