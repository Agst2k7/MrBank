#ifndef MOVIMENTACOES_H
#define MOVIMENTACOES_H

typedef enum{
    PIX = 1,
    BOLETO = 2,
    TRANFERENCIA = 3,
    DIVIDA = 4
} TIPO_MOVIMENTACAO;

typedef struct{
    int ID;
    int IDContaOrigem;
    int IDContaDestino;
    long long int valor;
    TIPO_MOVIMENTACAO tipo;
}MOVIMENTACAO;

#endif