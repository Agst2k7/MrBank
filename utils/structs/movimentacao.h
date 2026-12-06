#ifndef MOVIMENTACAO_H
#define MOVIMENTACAO_H

struct BANCO_CONTAS;
struct BANCO_USUARIOS;

//--------------------------------------------------------------------------------------------------------------------------------------------//

// DECLARACOES DAS STRUCTS PARA O ARMAZENAMENTO DE INFORMAÇÕES

//--------------------------------------------------------------------------------------------------------------------------------------------//

typedef enum
{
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

struct BANCO_MOVIMENTACOES
{
    struct MOVIMENTACAO* movimentacoes;
    int total_movimentacoes;
    int ID_atual_movimentacoes;
    unsigned int tamanho_vetor;
};

void Inicializar_Banco_Movimentacoes(struct BANCO_MOVIMENTACOES* banco_movimentacoes);
void Salvar_Banco_Movimentacoes(const struct BANCO_MOVIMENTACOES* banco_movimentacoes);

//--------------------------------------------------------------------------------------------------------------------------------------------//

//CRIACAO DAS FUNCOES DE BUSCA (POR ID)

//--------------------------------------------------------------------------------------------------------------------------------------------//

int BuscaIndiceMovimentacaoPorID(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const int* ID_Desejado);

//--------------------------------------------------------------------------------------------------------------------------------------------//

// CRUD DA MOVIMENTACAO

//--------------------------------------------------------------------------------------------------------------------------------------------//

void CadastrarMovimentacao(struct BANCO_MOVIMENTACOES* banco_movimentacoes, struct BANCO_CONTAS* banco_contas);
void ConsultarMovimentacao(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios);
void AlterarMovimentacao(struct BANCO_MOVIMENTACOES* banco_movimentacoes, struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios);
void DeletarMovimentacao(struct BANCO_MOVIMENTACOES* banco_movimentacoes, struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios);

void MostrarMovimentacoes(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios);
void RelatorioMovimentacoes(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios);

#endif