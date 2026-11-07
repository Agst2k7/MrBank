#include "MOVIMENTACAO.h"
#include <stdio.h>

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

static int LerMovimentacao(struct MOVIMENTACAO *m)
{
    char resposta;
    int tipo;

    printf("Digite o ID da conta de origem: ");
    scanf("%d", &m->ID_ContaOrigem);

    printf("Digite o ID da conta de destino: ");
    scanf("%d", &m->ID_ContaDestino);

    printf("Qual o valor da operacao (em reais): ");
    scanf("%d", &m->valor);

    printf("Qual o tipo de transferencia: ");
    printf("1 - PIX");
    printf("2 - BOLETO");
    printf("3 - TRANSFERENCIA");
    printf("4 - DIVIDA");
    scanf("%d", &tipo);
    m->tipo_movimentacao = (TIPO_MOVIMENTACAO)tipo;

    printf("\nConfirme os dados:\n");
    printf("Origem: %d | Destino: %d | Valor: %lld | Tipo: %d\n", m->ID_ContaOrigem, m->ID_ContaDestino, m->valor, m->tipo_movimentacao);

    printf("Deseja continuar? (s/n): ");
    scanf(" %c", &resposta);

    return (resposta == 's' || resposta == 'S');
}

int CriarMovimentacao(struct BANCO_MOVIMENTACOES *banco)
{
    if (banco->total_movimentacoes >= MAX_MOVIMENTACOES)
    {
        printf("Banco de movimentações cheio.\n");
        return 0;
    }

    struct MOVIMENTACAO m;
    if (!LerMovimentacao(&m))
    {
        printf("Operação cancelada.\n");
        return 0;
    }

    m.ID_Movimentacao = banco->ID_atual_movimentacoes++;
    banco->movimentacoes[banco->total_movimentacoes++] = m;
    printf("Movimentação %d registrada!\n", m.ID_Movimentacao);
    return 1;
}

// Descarta o que sobrou no buffer do teclado (inclusive o \n)
static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Devolve o nome do tipo para exibir na tela
static const char *nome_tipo(TIPO_MOVIMENTACAO tipo) {
    switch (tipo) {
        case PIX:          return "PIX";
        case BOLETO:       return "BOLETO";
        case TRANFERENCIA: return "TRANSFERENCIA";
        case DIVIDA:       return "DIVIDA";
        default:           return "DESCONHECIDO";
    }
}

// Mostra os dados de uma movimentação (valor guardado em centavos -> reais)
static void imprimir_movimentacao(const struct MOVIMENTACAO *m) {
    printf("ID: %d | Origem: %d | Destino: %d | Valor: R$ %lld,%02lld | Tipo: %s\n",
           m->ID_Movimentacao, m->ID_ContaOrigem, m->ID_ContaDestino,
           m->valor / 100, m->valor % 100,
           nome_tipo(m->tipo_movimentacao));
}

// READ (todas): lista todas as movimentações registradas
void listar_movimentacoes(const struct BANCO_MOVIMENTACOES *banco) {
    if (banco->total_movimentacoes == 0) {
        printf("Nenhuma movimentação registrada.\n");
        return;
    }

    printf("\n--- Movimentações (%d) ---\n", banco->total_movimentacoes);
    for (int i = 0; i < banco->total_movimentacoes; i++) {
        imprimir_movimentacao(&banco->movimentacoes[i]);
    }
}

// READ (uma): pede um ID e mostra a movimentação correspondente
void buscar_movimentacao(struct BANCO_MOVIMENTACOES *banco) {
    int id;

    printf("ID da movimentação: ");
    while (scanf("%d", &id) != 1 || id <= 0) {
        limpar_buffer();
        printf("ID inválido. Digite um número inteiro positivo: ");
    }
    limpar_buffer();

    int indice = BuscarMovimentacaoPorId(id, banco->movimentacoes,
                                         banco->total_movimentacoes);
    if (indice == -1) {
        printf("Movimentação %d não encontrada.\n", id);
        return;
    }

    imprimir_movimentacao(&banco->movimentacoes[indice]);
}

// UPDATE: altera uma movimentação existente
// Retorna 1 se alterou, 0 se não encontrou ou foi cancelado
int atualizar_movimentacao(struct BANCO_MOVIMENTACOES *banco) {
    if (banco->total_movimentacoes == 0) {
        printf("Nenhuma movimentação registrada.\n");
        return 0;
    }

    int id;
    printf("ID da movimentação que deseja alterar: ");
    while (scanf("%d", &id) != 1 || id <= 0) {
        limpar_buffer();
        printf("ID inválido. Digite um número inteiro positivo: ");
    }
    limpar_buffer();

    int indice = BuscarMovimentacaoPorId(id, banco->movimentacoes,
                                         banco->total_movimentacoes);
    if (indice == -1) {
        printf("Movimentação %d não encontrada.\n", id);
        return 0;
    }

    printf("\nDados atuais:\n");
    imprimir_movimentacao(&banco->movimentacoes[indice]);

    printf("\nDigite os novos dados:\n");
    struct MOVIMENTACAO nova;
    if (!ler_movimentacao(&nova)) {
        printf("Operação cancelada.\n");
        return 0;
    }

    nova.ID_Movimentacao = id;                 // o ID nunca muda
    banco->movimentacoes[indice] = nova;       // substitui a antiga

    printf("Movimentação %d atualizada!\n", id);
    return 1;
}

// DELETE: remove uma movimentação existente
// Retorna 1 se removeu, 0 se não encontrou ou foi cancelado
int remover_movimentacao(struct BANCO_MOVIMENTACOES *banco) {
    if (banco->total_movimentacoes == 0) {
        printf("Nenhuma movimentação registrada.\n");
        return 0;
    }

    int id;
    printf("ID da movimentação que deseja remover: ");
    while (scanf("%d", &id) != 1 || id <= 0) {
        limpar_buffer();
        printf("ID inválido. Digite um número inteiro positivo: ");
    }
    limpar_buffer();

    int indice = BuscarMovimentacaoPorId(id, banco->movimentacoes,
                                         banco->total_movimentacoes);
    if (indice == -1) {
        printf("Movimentação %d não encontrada.\n", id);
        return 0;
    }

    printf("\nMovimentação a ser removida:\n");
    imprimir_movimentacao(&banco->movimentacoes[indice]);

    char resp;
    do {
        printf("Tem certeza que deseja remover? (s/n): ");
        scanf(" %c", &resp);
        limpar_buffer();

        if (resp != 's' && resp != 'S' && resp != 'n' && resp != 'N') {
            printf("Resposta inválida. Digite s ou n.\n");
        }
    } while (resp != 's' && resp != 'S' && resp != 'n' && resp != 'N');

    if (resp == 'n' || resp == 'N') {
        printf("Operação cancelada.\n");
        return 0;
    }

    // Desloca as movimentações seguintes uma posição para trás
    for (int i = indice; i < banco->total_movimentacoes - 1; i++) {
        banco->movimentacoes[i] = banco->movimentacoes[i + 1];
    }
    banco->total_movimentacoes--;

    printf("Movimentação %d removida!\n", id);
    return 1;
}