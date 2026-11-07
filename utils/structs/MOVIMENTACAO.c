#include "MOVIMENTACAO.h"

int BuscarMovimentacaoPorId(int ID_Movimentacao, struct MOVIMENTACAO *array, int tamanho_array)
{
    for (int i = 0; i < tamanho_array; i++)
    {
        if (ID_Movimentacao == (array + i)->ID_Movimentacao)
        {
            return i;
        }
    }

    return -1;
}

int BuscarMovimentacaoPorIdOrigem(int ID_ContaOrigem, struct MOVIMENTACAO *array, int tamanho_array)
{
    for (int i = 0; i < tamanho_array; i++)
    {
        if (ID_ContaOrigem == (array + i)->ID_ContaOrigem)
        {
            return i;
        }
    }

    return -1;
}

int BuscarMovimentacaoPorIdContaDestino(int ID_ContaDestino, struct MOVIMENTACAO *array, int tamanho_array)
{
    for (int i = 0; i < tamanho_array; i++)
    {
        if (ID_ContaDestino == (array + i)->ID_ContaDestino)
        {
            return i;
        }
    }

    return -1;
}

int BuscarMovimentacaoPorValor(long long int valor, struct MOVIMENTACAO *array, int tamanho_array)
{
    for (int i = 0; i < tamanho_array; i++)
    {
        if (valor == (array + i)->valor)
        {
            return i;
        }
    }

    return -1;
}

int BuscarMovimentacaoPorTipo(TIPO_MOVIMENTACAO tipo_movimentacao, struct MOVIMENTACAO *array, int tamanho_array)
{
    for (int i = 0; i < tamanho_array; i++)
    {
        if (tipo_movimentacao == (array + i)->tipo_movimentacao)
        {
            return i;
        }
    }

    return -1;
}
