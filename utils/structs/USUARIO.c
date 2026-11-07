#include <stdio.h>
#include <math.h>
#include "../utilitades/UTILIDADES.h"
#include "MOVIMENTACAO.h"
#include "CONTA.h"
#include "USUARIO.h"

void Inicializar_Banco_Usuarios(struct BANCO_USUARIOS* banco_usuarios){
    if(banco_usuarios != NULL){
        banco_usuarios->total_usuarios = 0;
        banco_usuarios->ID_atual_usuarios = 1;
    }

    return;
}

int BuscaIndiceUsuarioPorID(const struct BANCO_USUARIOS* banco_usuarios, const int* ID_Desejado){
    for(int i=0; i<(banco_usuarios->total_usuarios); i++){
        if((banco_usuarios->usuario+i)->ID == (*ID_Desejado)){
            return i;
        }
    }

    return -1;
}

int UsuarioTemConta(const struct BANCO_CONTAS* banco_contas, const int* ID_Desejado){
    for(int i=0; i<(banco_contas->total_contas); i++){
        if(((banco_contas->contas+i)->ID_Usuario) == (*ID_Desejado)){
            return 1;
        }
    }

    return 0;
}

void CadastrarUsuario(struct BANCO_USUARIOS* banco_usuarios){
    if((banco_usuarios->total_usuarios) < MAX_USUARIOS){
        int i = (banco_usuarios->total_usuarios);

        limpabuffer();
        scanf(" %255[^\n]", (banco_usuarios->usuario+i)->nome);
        limpabuffer();
        scanf(" %11s", (banco_usuarios->usuario+i)->cpf);
        limpabuffer();
        scanf(" %11s", (banco_usuarios->usuario+i)->telefone);
        limpabuffer();
        
        scanf("%hd", &((banco_usuarios->usuario+i)->isAdmin));
        limpabuffer();
        if(((banco_usuarios->usuario+i)->isAdmin) != 0){
            scanf(" %999s", (banco_usuarios->usuario+i)->hash_senha);
            limpabuffer();
        }

        (banco_usuarios->usuario+i)->ID = banco_usuarios->ID_atual_usuarios;
        banco_usuarios->ID_atual_usuarios++;

        banco_usuarios->total_usuarios++;
    }
    
    else{
        printf("\nMaximo de usuarios atingido! Retornando...\n");
    }

    return;
}

void ConsultarUsuario(const struct BANCO_USUARIOS* banco_usuarios){
    if((banco_usuarios->total_usuarios) == 0){
        printf("\nNao ha usuarios registrados. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID do USUARIO que deseja CONSULTAR (apenas numeros): ");
        limpabuffer();
        int LeituraValida = scanf("%d", &ID_Desejado);

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.\n");
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);

    if(i != -1){
        printf("\nID do Usuario: %d\n", (banco_usuarios->usuario+i)->ID);
        printf("Nome do Usuario: %s\n", (banco_usuarios->usuario+i)->nome);
        printf("CPF do Usuario: %s\n", (banco_usuarios->usuario+i)->cpf);
        printf("Telefone do Usuario: %s\n", (banco_usuarios->usuario+i)->telefone);

        if((banco_usuarios->usuario+i)->isAdmin == 0){
            printf("Tipo de Usuario: Cliente\n");
        }
        else{
            printf("Tipo de Usuario: Gerente\n");
        }

        limpabuffer();
        printf("\nPressione ENTER para avançar...");
        limpabuffer();
    }

    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
    }

    return;
}

void AlterarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas){
    if((banco_usuarios->total_usuarios) == 0){
        printf("\nNao ha usuarios registrados. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID do USUARIO que deseja ALTERAR (apenas numeros): ");
        limpabuffer();
        int LeituraValida = scanf("%d", &ID_Desejado);

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.\n");
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);
    if(i != -1){
        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            printf("\nNao e permitido alterar dados de USUARIOS com conta ativa.\nRetornando...\n");
        }
        else{
            int opcao;
            do{
                printf("\n- Dados atuais do Usuario de ID < %d > -\n", (banco_usuarios->usuario+i)->ID);
                printf("Nome do Usuario: %s\n", (banco_usuarios->usuario+i)->nome);
                printf("CPF do Usuario: %s\n", (banco_usuarios->usuario+i)->cpf);
                printf("Telefone do Usuario: %s\n", (banco_usuarios->usuario+i)->telefone);

                if((banco_usuarios->usuario+i)->isAdmin == 0){
                    printf("Tipo de Usuario: Cliente\n");
                }
                else{
                    printf("Tipo de Usuario: Gerente\n");
                }

                printf("\nCampos disponiveis para alteracao:\n");
                printf("(1) - Nome || (2) - CPF || (3) - Telefone || (4) - Tipo de Usuario || (*) - Sair (Digite outra opcao)\nDigite a opcao desejada: ");
                limpabuffer();
                scanf("%d", &opcao);

                switch(opcao){
                    case 1:
                    limpabuffer();
                    scanf(" %255[^\n]", (banco_usuarios->usuario+i)->nome);
                    break;

                    case 2:
                    limpabuffer();
                    scanf(" %11s", (banco_usuarios->usuario+i)->cpf);
                    break;

                    case 3:
                    limpabuffer();
                    scanf(" %11s", (banco_usuarios->usuario+i)->telefone);
                    break;

                    case 4:
                    limpabuffer();
                    scanf("%hd", &((banco_usuarios->usuario+i)->isAdmin));
                    if(((banco_usuarios->usuario+i)->isAdmin) != 0){
                        limpabuffer();
                        scanf(" %999s", (banco_usuarios->usuario+i)->hash_senha);
                    }
                    printf("Essa alteracao surtira efeito no login apenas apos reiniciar o programa.\n");
                    break;

                    default:
                    printf("\nSaindo...\n");
                    break;

                }

            } while(opcao>=1 && opcao<=4);
        }
    }
    
    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
    }

    return;
}





void DeletarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas){
    if((banco_usuarios->total_usuarios) == 0){
        printf("\nNao ha usuarios registrados. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID do USUARIO que deseja DELETAR (apenas numeros): ");
        limpabuffer();
        int LeituraValida = scanf("%d", &ID_Desejado);

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.\n");
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);
    if(i != -1){
        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            printf("Nao e permitido deletar USUARIOS com conta ativa.\nRetornando...\n");
        }
        
        else{
            printf("\n- Dados do Usuario de ID < %d > -\n", (banco_usuarios->usuario+i)->ID);
            printf("Nome do Usuario: %s\n", (banco_usuarios->usuario+i)->nome);
            printf("CPF do Usuario: %s\n", (banco_usuarios->usuario+i)->cpf);
            printf("Telefone do Usuario: %s\n", (banco_usuarios->usuario+i)->telefone);

            if((banco_usuarios->usuario+i)->isAdmin == 0){
                printf("Tipo de Usuario: Cliente\n");
            }
            else{
                printf("Tipo de Usuario: Gerente\n");
            }

            printf("\nTEM CERTEZA QUE DESEJA DELETAR ESSE USUARIO?\n");
            printf("(1) - Sim; deletar e sair || (*) - Nao; cancelar e sair (Digite outra opcao)\nDigite a opcao desejada: ");
            int opcao;
            limpabuffer();
            scanf("%d", &opcao);
            if(opcao == 1){
                for(int j=i; j<((banco_usuarios->total_usuarios) - 1); j++){
                    *(banco_usuarios->usuario+j) = *(banco_usuarios->usuario+j+1);
                }
                if((banco_usuarios->total_usuarios) > 0){
                    (banco_usuarios->total_usuarios)--;
                }

                printf("Usuario deletado. Saindo...\n");
            }
            else{
                printf("\nAcao cancelada. Saindo...\n");
            }
            
        }
    }

    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
    }

    return;
}

void MostrarUsuarios(const struct BANCO_USUARIOS* banco_usuarios){
    if((banco_usuarios->total_usuarios) > 0){
        for(int i=0; i<(banco_usuarios->total_usuarios); i++){
            printf("\nID do Usuario: %d\n", (banco_usuarios->usuario+i)->ID);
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
            
    }

    else{
        printf("\nNao ha usuarios em nosso banco de dados. Retornando...\n");
    }

    return;
}
