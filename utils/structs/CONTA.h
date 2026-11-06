#ifndef CONTA_H
#define CONTA_H

#define TAM_MAX_SENHA 1000

typedef struct{
    unsigned int ID_conta;
    unsigned int ID_cliente;
    long long int saldo;
    unsigned char hash_senha[TAM_MAX_SENHA];
    short int isAdmin;
} CONTA;

#endif