//verifique compile.txt para compilar o programa corretamente

#include <stdio.h>
#include <math.h>
#include <string.h>

#include "./authentification/auth.h"
#include "./CLI/CLI.h"
#include "./CLI/inputs.h"
#include "./utils/encrypt/encryption.h"
#include "./utils/file_manager/fileManager.h"
#include "./utils/utilitades/UTILIDADES.h"
#include "./utils/file_manager/fileManagerContas.h"
#include "./utils/file_manager/fileManagerMovimentacoes.h"
#include "./utils/file_manager/fileManagerUsuarios.h"

#include "./utils/structs/CONTA.h"
#include "./utils/structs/USUARIO.h"
#include "./utils/structs/MOVIMENTACAO.h"



typedef enum{
    LOGIN_PAGE,
    MAIN_MENU,
    CONSULTAR_CONTA,
    CONSULTAR_USUARIO,
    CONSULTAR_MOVIMENTACAO,
    LISTAR_USUARIOS,
    LISTAR_CONTAS,
    LISTAR_MOVIMENTACOES,
    CRIAR_USUARIO,
    CRIAR_CONTA,
    CRIAR_MOVIMENTACAO,
    EDITAR_CONTA,
    EDITAR_USUARIO,
    EDITAR_MOVIMENTACAO,
    DELETAR_USUARIO,
    DELETAR_CONTA,
    DELETAR_MOVIMENTACAO,
    MANUTENCAO,
    EXIT
}STEP;

int main(){

    init_contas();
    init_movimentacoes();
    init_usuarios();

    struct BANCO_CONTAS banco_contas;
    Inicializar_Banco_Contas(&banco_contas);

    struct BANCO_USUARIOS banco_usuarios;
    Inicializar_Banco_Usuarios(&banco_usuarios);

    struct BANCO_MOVIMENTACOES banco_movimentacoes;
    Inicializar_Banco_Movimentacoes(&banco_movimentacoes);

    carregar_usuarios(&banco_usuarios);
    carregar_contas(&banco_contas);
    //carregar_movimentacoes(&banco_movimentacoes);
    
    int logged = 0;

    STEP step = MAIN_MENU;

    while(1){
        clearScr();
        if(logged == 0){ step = LOGIN_PAGE; }

        switch (step)
        {
            case LOGIN_PAGE: {
                int inputInt;
                printLoginPage();
                while (scanf("%d", &inputInt) != 1 || inputInt >1 || inputInt <0) {
                    limpabuffer();
                }

                limpabuffer();
                clearScr();
                if(inputInt == 0){ return 0; }
                
                char inputStr[256];
                char input_senha[1000];
                int index;
                struct USUARIO user = {0};
                puts("Insira seu usuário:\n");
                get_str(inputStr, 256);
                clearScr();
                puts("Insira a senha:\n");
                printf("\033[30;40m");
                get_str(input_senha, 1000);
                printf("\033[0m");
                clearScr();
                if(searchAdmin(inputStr, &index)!=0){
                    puts("Admin não encontrado.\n");
                    break;
                };
                getAdminByIndex(&user, index);
                logged = !authUser(&user, input_senha);
                if(logged == 0){
                    puts("Usuário ou senha incorretos.\n");
                    pressEnterToContinue();
                    break;
                }
                step = MAIN_MENU;
                break;
            }

        
            case MAIN_MENU:{
                printMainMenu();
                int inputInt;
                while (scanf("%d", &inputInt) != 1 || inputInt > 15 || inputInt < 0) {
                    limpabuffer();
                }

                limpabuffer();

                if(inputInt == 0){ logged = 0; }
                else if(inputInt == 1){ step = LISTAR_USUARIOS; }
                else if(inputInt == 2){ step = LISTAR_CONTAS; }
                else if(inputInt == 3){ step = LISTAR_MOVIMENTACOES; }
                else if(inputInt == 4){ step = CONSULTAR_USUARIO; }
                else if(inputInt == 5){ step = CONSULTAR_CONTA; }
                else if(inputInt == 6){ step = CONSULTAR_MOVIMENTACAO; }
                else if(inputInt == 7){ step = EDITAR_USUARIO; }
                else if(inputInt == 8){ step = EDITAR_CONTA; }
                else if(inputInt == 9){ step = EDITAR_MOVIMENTACAO; }
                else if(inputInt == 10){ step = CRIAR_USUARIO; }
                else if(inputInt == 11){ step = CRIAR_CONTA; }
                else if(inputInt == 12){ step = CRIAR_MOVIMENTACAO; }
                else if(inputInt == 13){ step = DELETAR_USUARIO; }
                else if(inputInt == 14){ step = DELETAR_CONTA; }
                else if(inputInt == 15){ step = DELETAR_MOVIMENTACAO; }
                else{ step = MAIN_MENU; }

                break;
            }
            
            case LISTAR_USUARIOS:{
                MostrarUsuarios(&banco_usuarios);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case LISTAR_CONTAS:{
                MostrarContas(&banco_contas);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case LISTAR_MOVIMENTACOES:{
                step = MANUTENCAO;
                break;
            }

            case CONSULTAR_USUARIO:{
                ConsultarUsuario(&banco_usuarios);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case CONSULTAR_CONTA:{
                ConsultarConta(&banco_contas);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case CONSULTAR_MOVIMENTACAO:{
                step = MANUTENCAO;
                break;
            }

            case EDITAR_USUARIO:{
                AlterarUsuario(&banco_usuarios, &banco_contas);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case EDITAR_CONTA:{
                AlterarConta(&banco_contas,  &banco_movimentacoes, &banco_usuarios);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }
            
            case EDITAR_MOVIMENTACAO:{
                step = MANUTENCAO;
                break;
            }

            case CRIAR_USUARIO:{
                CadastrarUsuario(&banco_usuarios);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case CRIAR_CONTA:{
                CadastrarConta(&banco_contas, &banco_usuarios);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case CRIAR_MOVIMENTACAO:{
                step = MANUTENCAO;
                break;
            }

            case DELETAR_USUARIO:{
                DeletarUsuario(&banco_usuarios, &banco_contas);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case DELETAR_CONTA:{
                DeletarConta(&banco_contas, &banco_movimentacoes);
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case DELETAR_MOVIMENTACAO:{
                step = MANUTENCAO;
                break;
            }

            case MANUTENCAO:{
                puts("Essa opção está em desenvolvimento");
                step = MAIN_MENU;
                pressEnterToContinue();
                break;
            }

            case EXIT:
                return 0;
        
            default:
                break;
            }

    }
}

    