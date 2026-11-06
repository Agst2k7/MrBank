#include <stdio.h>
#include "USUARIO.h"

void Inicializar_BancoUsuarios(BANCO_USUARIOS* banco_usuarios){
    if(banco_usuarios != NULL){
        banco_usuarios->total_usuarios = 0;
        banco_usuarios->ID_atual_usuarios = 1;
    }

    return;
}

int BuscaIndiceUsuarioPorID(const BANCO_USUARIOS* banco_usuarios, const int* ID_Desejado){
    int indice;
    for(int i=0; i<(banco_usuarios->total_usuarios); i++){
        if((banco_usuarios->usuario+i)->ID == (*ID_Desejado)){
            indice = i;
            return indice;
        }
    }

    return -1;
}

void ConsultarUsuario(const BANCO_USUARIOS* banco_usuarios){
    int ID_Desejado;
    printf("\nDigite o ID do usuario que deseja consultar: ");
    scanf("%d", &ID_Desejado);

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);

    if(i != -1){
        printf("\nID do Usuario: %d\n", ID_Desejado);
        printf("Nome do Usuario: %s\n", (banco_usuarios->usuario+i)->nome);
        printf("CPF do Usuario: %s\n", (banco_usuarios->usuario+i)->cpf);
        printf("Telefone do Usuario: %s\n", (banco_usuarios->usuario+i)->telefone);

        if((banco_usuarios->usuario+i)->isAdmin == 0){
            printf("Tipo de Usuario: Cliente\n");
        }
        else{
            printf("Tipo de Usuario: Gerente\n");
        }
    }

    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
    }

    return;
}

void CadastrarUsuario(BANCO_USUARIOS* banco_usuarios, const int max_usuarios){
    if((banco_usuarios->total_usuarios) < max_usuarios){
        int i = (banco_usuarios->total_usuarios);

        scanf("%255s", (banco_usuarios->usuario+i)->nome);
        scanf("%11s", (banco_usuarios->usuario+i)->cpf);
        scanf("%11s", (banco_usuarios->usuario+i)->telefone);
        
        scanf("%hd", (banco_usuarios->usuario+i)->isAdmin);
        if(((banco_usuarios->usuario+i)->isAdmin) != 0){
            scanf("%999s", (banco_usuarios->usuario+i)->hash_senha);
        }

        (banco_usuarios->usuario+i)->ID = banco_usuarios->ID_atual_usuarios;
        banco_usuarios->ID_atual_usuarios++;
    }
    
    else{
        printf("\nMaximo de usuarios atingido! Retornando...\n");
    }

    return;
}

