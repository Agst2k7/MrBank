#ifndef CONTA_H
#define CONTA_H

#define TAM_MAX_SENHA 1000

typedef enum{
    CORRENTE = 1,
    POUPANÇA = 2,
    SALARIO = 3,
    MISTA = 4
} TIPO_CONTA;

typedef struct{
    int ID_Conta;
    int ID_Usuario;
    long long int saldo;
    TIPO_CONTA tipo_conta;
} CONTA;

typedef struct{
    CONTA contas[5];
    int totalcontas;
} BANCO_CONTAS;

int BuscaIndiceContaPorID(const BANCO_CONTAS* banco_contas, const int* ID);

#endif