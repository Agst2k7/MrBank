#ifndef MOVIMENTACAO_H
#define MOVIMENTACAO_H

#define MAX_MOVIMENTACOES 5

typedef enum{
    PIX = 1,
    BOLETO = 2,
    TRANFERENCIA = 3,
    DIVIDA = 4
} TIPO_MOVIMENTACAO;

struct MOVIMENTACAO{
    int ID_Movimentacao;
    int ID_ContaOrigem;
    int ID_ContaDestino;
    long long int valor;
    TIPO_MOVIMENTACAO tipo_movimentacao;
};

struct BANCO_MOVIMENTACOES{
    struct MOVIMENTACAO movimentacoes[MAX_MOVIMENTACOES];
    int total_movimentacoes;
    int ID_atual_movimentacoes;
};

#endif