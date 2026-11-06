#ifndef MOVIMENTACAO_H
#define MOVIMENTACAO_H

typedef enum{
    PIX = 1,
    BOLETO = 2,
    TRANFERENCIA = 3,
    DIVIDA = 4
} TIPO_MOVIMENTACAO;

typedef struct{
    int ID_Movimentacao;
    int ID_ContaOrigem;
    int ID_ContaDestino;
    long long int valor;
    TIPO_MOVIMENTACAO tipo_movimentacao;
} MOVIMENTACAO;

#endif