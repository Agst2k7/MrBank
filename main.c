#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#include "./utils/CLI/CLI.h"
#include "./utils/CLI/menus.h"

#include "./utils/utilidades/utilidades.h"

#include "./utils/structs/usuario.h"
#include "./utils/structs/conta.h"
#include "./utils/structs/movimentacao.h"

#include "./utils/authentification/auth.h"

int main(){

    srand((unsigned int)time(NULL)); //inicializa uma seed para gerar valores pseudoaleatorios

    int banco_usuarios_existe = 1;
    
    struct BANCO_USUARIOS banco_usuarios;
    struct BANCO_CONTAS banco_contas;
    struct BANCO_MOVIMENTACOES banco_movimentacoes;
    Inicializar_Banco_Usuarios(&banco_usuarios, &banco_usuarios_existe);
    Inicializar_Banco_Contas(&banco_contas);
    Inicializar_Banco_Movimentacoes(&banco_movimentacoes);

    if(banco_usuarios_existe == 0){
        criarDefaultAdmin(&banco_usuarios);
    }

    int opcaologin;
    int opcao;
    int opcaoCRUD;
    
    LoginCLI(&opcaologin);
    
    if(opcaologin == 1){
        limpabuffer();
        while(1){
            if(login(&banco_usuarios)){
                puts(GREEN"Acesso liberado."RESET);
                sleep(2);
                break;
            }
            sleep(1);
            puts(RED"Acesso Negado."RESET);
            sleep(2);
        }
        
        do{
            limpatela();
            MenuInicial(&opcao);

            switch(opcao){
                case 1:
                MenuCRUDusuario(&opcaoCRUD);
                switch(opcaoCRUD){
                    case 1: CadastrarUsuario(&banco_usuarios); break;
                    case 2: ConsultarUsuario(&banco_usuarios); break;
                    case 3: AlterarUsuario(&banco_usuarios, &banco_contas); break;
                    case 4: DeletarUsuario(&banco_usuarios, &banco_contas); break;
                    default:
                    limpatela();
                    aperteENTER();
                    break;
                }
                break;

                case 2:
                MenuCRUDconta(&opcaoCRUD);
                switch(opcaoCRUD){
                    case 1: CadastrarConta(&banco_contas, &banco_usuarios); break;
                    case 2: ConsultarConta(&banco_contas); break;
                    case 3: AlterarConta(&banco_contas, &banco_movimentacoes, &banco_usuarios); break;
                    case 4: DeletarConta(&banco_contas, &banco_movimentacoes); break;
                    default:
                    limpatela();
                    aperteENTER();
                    break;
                }
                break;

                case 3:
                MenuCRUDmovimentacao(&opcaoCRUD);
                switch(opcaoCRUD){
                    case 1: CadastrarMovimentacao(&banco_movimentacoes, &banco_contas); break;
                    case 2: ConsultarMovimentacao(&banco_movimentacoes, &banco_contas, &banco_usuarios); break;
                    case 3: AlterarMovimentacao(&banco_movimentacoes, &banco_contas, &banco_usuarios); break;
                    case 4: DeletarMovimentacao(&banco_movimentacoes, &banco_contas, &banco_usuarios); break;
                    default:
                    limpatela();
                    aperteENTER();
                    break;
                }
                break;

                case 4:
                MostrarUsuarios(&banco_usuarios);
                break;

                case 5:
                MostrarContas(&banco_contas);
                break;

                case 6:
                MostrarMovimentacoes(&banco_movimentacoes, &banco_contas, &banco_usuarios);
                break;

                case 7:
                RelatorioMovimentacoes(&banco_movimentacoes, &banco_contas, &banco_usuarios);
                break;
                
                default:
                break;
            }
            
        } while(opcao != 0);
    }

    Salvar_Banco_Usuarios(&banco_usuarios);
    Salvar_Banco_Contas(&banco_contas);
    Salvar_Banco_Movimentacoes(&banco_movimentacoes);

    limpatela();
    return 0;
}