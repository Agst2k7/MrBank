#ifndef CONTA_H
#define CONTA_H

struct BANCO_USUARIOS;
struct BANCO_MOVIMENTACOES;

typedef enum{
    CORRENTE = 1,
    POUPANÇA = 2,
    MISTA = 3
} TIPO_CONTA;

struct CONTA{
    int ID_Conta;
    int ID_Usuario;
    TIPO_CONTA tipo_conta;
    long long int saldo;
};

struct BANCO_CONTAS{
    struct CONTA* contas;
    int total_contas;
    int ID_atual_contas;
    unsigned int tamanho_vetor;
};

void Inicializar_Banco_Contas(struct BANCO_CONTAS* banco_contas);
void Salvar_Banco_Contas(const struct BANCO_CONTAS* banco_contas);

int BuscaIndiceContaPorID(const struct BANCO_CONTAS* banco_contas, const int* ID_Desejado);
int ContaTemMovimentacao(const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const int* ID_Desejado);

void CadastrarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_USUARIOS* banco_usuarios);
void ConsultarConta(struct BANCO_CONTAS* banco_contas);
void AlterarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_MOVIMENTACOES* banco_movimentacoes, const struct BANCO_USUARIOS* banco_usuarios);
void DeletarConta(struct BANCO_CONTAS* banco_contas, const struct BANCO_MOVIMENTACOES* banco_movimentacoes);

void MostrarContas(const struct BANCO_CONTAS* banco_contas);

#endif