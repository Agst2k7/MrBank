#include "movimentacao.h"
#include "../utilidades/utilidades.h"
#include <stdio.h>
#include <math.h>

void Inicializar_Banco_Movimentacoes(struct BANCO_MOVIMENTACOES* banco_movimentacoes){
    if(banco_movimentacoes != NULL){
        banco_movimentacoes->total_movimentacoes = 0;
        banco_movimentacoes->ID_atual_movimentacoes = 1;
    }

    return;
}

//--------------------------------------------------------------------------------------------------------------------------------------------//

// CRUD MOVIMENTACAO

//--------------------------------------------------------------------------------------------------------------------------------------------//

