#ifndef MOVIMENTACAO_H
#define MOVIMENTACAO_H

#define MAX_MOVIMENTACOES 5

typedef enum{
    PIX = 1,
    BOLETO = 2,
    TRANFERENCIA = 3,
    DIVIDA = 4
} TIPO_MOVIMENTACAO;

struct MOVIMENTACAO
{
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

int BuscarMovimentacaoPorId(int ID_Movimentacao, struct MOVIMENTACAO *array, int tamanho_array);
int BuscarMovimentacaoPorIdOrigem(int ID_ContaOrigem, struct MOVIMENTACAO *array, int tamanho_array);
int BuscarMovimentacaoPorIdContaDestino(int ID_ContaDestino, struct MOVIMENTACAO *array, int tamanho_array);
int BuscarMovimentacaoPorValor(long long int valor, struct MOVIMENTACAO *array, int tamanho_array);
int BuscarMovimentacaoPorTipo(TIPO_MOVIMENTACAO tipo_movimentacao, struct MOVIMENTACAO *array, int tamanho_array);

// CREATE
int CriarMovimentacao(struct BANCO_MOVIMENTACOES *banco);

// READ
void listar_movimentacoes(const struct BANCO_MOVIMENTACOES *banco);
void buscar_movimentacao(struct BANCO_MOVIMENTACOES *banco);

// UPDATE
int atualizar_movimentacao(struct BANCO_MOVIMENTACOES *banco);

// DELETE
int remover_movimentacao(struct BANCO_MOVIMENTACOES *banco);

#endif