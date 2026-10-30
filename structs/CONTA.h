#ifndef CONTA_H
#define CONTA_H

typedef enum{
    CORRENTE = 1,
    POUPANCA = 2,
    SALARIO = 3,
    MISTA = 4
} TIPOCONTA;

typedef struct{
    unsigned int ID_conta;
    unsigned int ID_cliente;
    unsigned int ID_gerente;
    TIPOCONTA tipo;
    long long int saldo;
} CONTA;

#endif