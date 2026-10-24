#ifndef CONTA_H
#define CONTA_H

typedef enum{
    CORRENTE = 1,
    POUPANCA = 2,
    SALARIO = 3,
    MISTA = 4
} TIPOCONTA;

typedef struct{
    unsigned int idconta;
    unsigned int idcliente;
    unsigned int idgerente;
    TIPOCONTA tipo;
    double saldo;
} CONTA;

#endif