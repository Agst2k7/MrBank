#ifndef CONTA_H
#define CONTA_H

#define MAX_CONTAS 5

typedef enum{
    CORRENTE = 1,
    POUPANÇA = 2,
    SALARIO = 3,
    MISTA = 4
} TIPO_CONTA;

struct BANCO_USUARIOS;

struct CONTA{
    int ID_Conta;
    int ID_Usuario;
    long long int saldo;
    TIPO_CONTA tipo_conta;
};

struct BANCO_CONTAS{
    struct CONTA contas[MAX_CONTAS];
    int total_contas;
    int ID_atual_contas;
};

int BuscaIndiceContaPorID(const struct BANCO_CONTAS* banco_contas, const int* ID);

#endif