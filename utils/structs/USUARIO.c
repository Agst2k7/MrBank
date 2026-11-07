#include <stdio.h>
#include "CONTA.h"
#include "UTILIDADES.h"
#include "USUARIO.h"

void Inicializar_BancoUsuarios(struct BANCO_USUARIOS* banco_usuarios){
    if(banco_usuarios != NULL){
        banco_usuarios->total_usuarios = 0;
        banco_usuarios->ID_atual_usuarios = 1;
    }

    return;
}

int BuscaIndiceUsuarioPorID(const struct BANCO_USUARIOS* banco_usuarios, const int* ID_Desejado){
    int indice;
    for(int i=0; i<(banco_usuarios->total_usuarios); i++){
        if((banco_usuarios->usuario+i)->ID == (*ID_Desejado)){
            indice = i;
            return indice;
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

void CadastrarUsuario(struct BANCO_USUARIOS* banco_usuarios, const int max_usuarios){
    if((banco_usuarios->total_usuarios) < max_usuarios){
        int i = (banco_usuarios->total_usuarios);

        limpabuffer();
        scanf(" %255[^\n]", (banco_usuarios->usuario+i)->nome);
        limpabuffer();
        scanf(" %11s", (banco_usuarios->usuario+i)->cpf);
        limpabuffer();
        scanf(" %11s", (banco_usuarios->usuario+i)->telefone);
        limpabuffer();
        
        scanf("%hd", (banco_usuarios->usuario+i)->isAdmin);
        limpabuffer();
        if(((banco_usuarios->usuario+i)->isAdmin) != 0){
            scanf(" %999s", (banco_usuarios->usuario+i)->hash_senha);
            limpabuffer();
        }

        (banco_usuarios->usuario+i)->ID = banco_usuarios->ID_atual_usuarios;
        banco_usuarios->ID_atual_usuarios++;
    }
    
    else{
        printf("\nMaximo de usuarios atingido! Retornando...\n");
    }

    return;
}

void ConsultarUsuario(const struct BANCO_USUARIOS* banco_usuarios){
    int ID_Desejado;
    printf("\nDigite o ID do usuario que deseja CONSULTAR: ");
    limpabuffer();
    scanf("%d", &ID_Desejado);
    limpabuffer();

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
    }

    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
    }

    return;
}

void AlterarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas){
    int ID_Desejado;
    printf("\nDigite o ID do usuario que deseja ALTERAR: ");
    limpabuffer();
    scanf("%d", &ID_Desejado);
    limpabuffer();

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);

    if(i != -1){
        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            printf("Nao e possivel alterar dados de usuarios com conta ativa.\nRetornando...\n");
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

                printf("\nQual campo deseja alterar?\n");
                printf("(1) - Nome || (2) - CPF || (3) - Telefone || (4) - Tipo de Usuario || (*) - Sair (Digite outra opcao)\n\n");
                limpabuffer();
                scanf("%d", &opcao);
                limpabuffer();
                switch(opcao){
                    case 1:
                    scanf(" %255[^\n]", (banco_usuarios->usuario+i)->nome);
                    limpabuffer();
                    break;

                    case 2:
                    scanf(" %11s", (banco_usuarios->usuario+i)->cpf);
                    limpabuffer();
                    break;

                    case 3:
                    scanf(" %11s", (banco_usuarios->usuario+i)->telefone);
                    limpabuffer();
                    break;

                    case 4:
                    scanf("%hd", (banco_usuarios->usuario+i)->isAdmin);
                    limpabuffer();
                    if(((banco_usuarios->usuario+i)->isAdmin) != 0){
                        scanf(" %999s", (banco_usuarios->usuario+i)->hash_senha);
                        limpabuffer();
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
    int ID_Desejado;
    printf("\nDigite o ID do usuario que deseja DELETAR: ");
    limpabuffer();
    scanf("%d", &ID_Desejado);
    limpabuffer();

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);

    if(i != -1){
        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            printf("Nao e possivel deletar usuarios com conta ativa.\nRetornando...\n");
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
            printf("(1) - Sim; deletar e sair || (*) - Nao; cancelar e sair (Digite outra opcao)\n");
            int opcao;
            limpabuffer();
            scanf("%d", &opcao);
            limpabuffer();
            if(opcao == 1){
                for(int j=i; j<((banco_usuarios->total_usuarios) - 1); j++){
                    *(banco_usuarios->usuario+j) = *(banco_usuarios->usuario+j+1);
                }
                (banco_usuarios->total_usuarios)--;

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
