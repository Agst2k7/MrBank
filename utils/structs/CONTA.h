#ifndef CONTA_H
#define CONTA_H

#define MAX_CONTAS 5

struct BANCO_USUARIOS;
struct BANCO_MOVIMENTACOES;

typedef enum{
    CORRENTE = 1,
    POUPANÇA = 2,
} TIPO_CONTA;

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

void Inicializar_Banco_Contas(struct BANCO_CONTAS* banco_contas);
int BuscaIndiceContaPorID(const struct BANCO_CONTAS* banco_contas, const int* ID_Desejado);
int ContaTemMovimentacao(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const int* ID_Desejado);

#endif