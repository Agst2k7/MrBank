//verifique compile.txt para compilar o programa corretamente

#include <stdio.h>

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
    LISTAR_USUARIOS,
    EXIT
}STEP;

int main(){

    init_contas();
    init_movimentacoes();
    init_usuarios();

    struct BANCO_CONTAS banco_contas= {0};

    struct BANCO_USUARIOS banco_usuarios = {0};

    
    //struct BANCO_MOVIMENTACOES banco_movimentacoes = {0};
    
    carregar_usuarios(&banco_usuarios);
    
    int logged = 0;

    STEP step = LOGIN_PAGE;

    while(1){
        clearScr();
        if(logged == 0){ step = LOGIN_PAGE; }

        switch (step)
        {
            case LOGIN_PAGE: {
                int inputInt;
                printLoginPage();
                scanf("%d", &inputInt);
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
                scanf("%d", &inputInt);
                limpabuffer();
                if(inputInt == 0){ logged = 0; }
                else if(inputInt == 1){ step = LISTAR_USUARIOS; }
                break;
            }
            
            case LISTAR_USUARIOS:{
                clearScr();
                for(int i=0; i<banco_usuarios.total_usuarios; ++i){
                    printf("%s\n", banco_usuarios.usuario[i].nome);
                }
                pressEnterToContinue();
                step = MAIN_MENU;
                break;
            }

            case EXIT:
                return 0;
        
            default:
                break;
            }
    }
      
}