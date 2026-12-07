#include <stdio.h>
#include <stdlib.h>
#include "../utilidades/utilidades.h"
#include "CLI.h"

void LoginCLI(int* popcao){
    limpatela();
    int leitura;
    printLogo();
    printf("[1] - Entrar || [0] Sair\n");
    printf("\nDigite o numero da opcao desejada: ");
    leitura = scanf("%d", popcao);
    if(leitura != 1 || (*popcao) < 0 || (*popcao) > 1){
        do{
            limpatela();
            printLogo();
            printf("[1] - Entrar || [0] Sair\n");
            printf("\nOpcao invalida! Digite novamente: ");
            limpabuffer();
            leitura = scanf("%d", popcao);
        } while(leitura != 1 || (*popcao) < 0 || (*popcao) > 1);

        return;
    }

}

void MenuInicial(int* popcao, struct USUARIO *admin_logado){

    limpatela();
    int leitura;
    printf("Bem vindo(a) %s ID#%d\n\n", admin_logado->nome, admin_logado->ID);
    printf(BLUE);
    printf("-- < MENU PRINCIPAL > --\n\n");
    printf(RESET);
    printf("Essas são as ações disponíveis:\n");
    printf(YELLOW);
    printf("\n1 - Menu CRUD USUARIO\n");
    printf("2 - Menu CRUD CONTA\n");
    printf("3 - Menu CRUD MOVIMENTACOES\n");
    printf("4 - Mostrar USUARIOS\n");
    printf("5 - Mostrar CONTAS\n");
    printf("6 - Mostrar MOVIMENTACOES\n");
    printf("7 - Relatorio de MOVIMENTACOES (tela e .txt)\n");
    printf("0 - Sair e Salvar\n");
    printf(RESET);
    printf("\n------------------------------\n");

    printf("Digite o número da opção desejada: ");
    leitura = scanf("%d", popcao);

    if(leitura!=1 || (*popcao)<0 || (*popcao)>7){
        do{
            limpatela();
            printf(BLUE);
            printf("-- < MENU PRINCIPAL > --\n\n");
            printf(RESET);
            printf("Essas são as ações disponíveis:\n");
            printf(YELLOW);
            printf("\n1 - Menu CRUD USUARIO\n");
            printf("2 - Menu CRUD CONTA\n");
            printf("3 - Menu CRUD MOVIMENTACOES\n");
            printf("4 - Mostrar USUARIOS\n");
            printf("5 - Mostrar CONTAS\n");
            printf("6 - Mostrar MOVIMENTACOES\n");
            printf("7 - Relatorio de MOVIMENTACOES (tela e .txt)\n");
            printf("0 - Sair e Salvar\n");
            printf(RESET);
            printf("\n------------------------------\n");

            printf("Opção inválida! Digite novamente: ");
            limpabuffer();
            leitura = scanf("%d", popcao);
        } while(leitura!=1 || (*popcao)<0 || (*popcao)>7);
    }

    return;
}

void MenuCRUDusuario(int* popcao){

    limpatela();
    limpabuffer();
    int leitura;
    printf(BLUE);
    printf("-- < CRUD USUARIO > --\n\n");
    printf(RESET);
    printf("Essas são as ações disponíveis:\n\n");
    printf(YELLOW);
    printf("1 - Cadastrar USUARIO (Create)\n");
    printf("2 - Consultar USUARIO (Read)\n");
    printf("3 - Alterar USUARIO (Update)\n");
    printf("4 - Deletar USUARIO (Delete)\n");
    printf("0 - Sair\n");
    printf(RESET);
    printf("\n------------------------------\n");

    printf("Digite o número da opção desejada: ");
    leitura = scanf("%d", popcao);

    if(leitura!=1 || (*popcao)<0 || (*popcao)>4){
        do{
            limpatela();
            printf(BLUE);
            printf("-- < CRUD USUARIO > --\n\n");
            printf(RESET);
            printf("Essas são as ações disponíveis:\n\n");
            printf(YELLOW);
            printf("1 - Cadastrar USUARIO (Create)\n");
            printf("2 - Consultar USUARIO (Read)\n");
            printf("3 - Alterar USUARIO (Update)\n");
            printf("4 - Deletar USUARIO (Delete)\n");
            printf("0 - Sair\n");
            printf(RESET);
            printf("\n------------------------------\n");
            printf("Opção inválida! Digite novamente: ");
            limpabuffer();
            leitura = scanf("%d", popcao);
        } while(leitura!=1 || (*popcao)<0 || (*popcao)>4);
    }

    return;
}

void MenuCRUDconta(int* popcao){

    limpatela();
    limpabuffer();
    int leitura;
    printf(BLUE);
    printf("-- < CRUD CONTA > --\n\n");
    printf(RESET);
    printf("Essas são as ações disponíveis:\n\n");
    printf(YELLOW);
    printf("1 - Cadastrar CONTA (Create)\n");
    printf("2 - Consultar CONTA (Read)\n");
    printf("3 - Alterar CONTA (Update)\n");
    printf("4 - Deletar CONTA (Delete)\n");
    printf("0 - Sair\n");
    printf(RESET);
    printf("\n------------------------------\n");

    printf("Digite o número da opção desejada: ");
    leitura = scanf("%d", popcao);

    if(leitura!=1 || (*popcao)<0 || (*popcao)>4){
        do{
            limpatela();
            printf(BLUE);
            printf("-- < CRUD CONTA > --\n\n");
            printf(RESET);
            printf("Essas são as ações disponíveis:\n\n");
            printf(YELLOW);
            printf("1 - Cadastrar CONTA (Create)\n");
            printf("2 - Consultar CONTA (Read)\n");
            printf("3 - Alterar CONTA (Update)\n");
            printf("4 - Deletar CONTA (Delete)\n");
            printf("0 - Sair\n");
            printf(RESET);
            printf("\n------------------------------\n");
            printf("Opção inválida! Digite novamente: ");
            limpabuffer();
            leitura = scanf("%d", popcao);
        } while(leitura!=1 || (*popcao)<0 || (*popcao)>4);
    }

    return;
}

void MenuCRUDmovimentacao(int* popcao){

    limpatela();
    limpabuffer();
    int leitura;
    printf(BLUE);
    printf("-- < CRUD MOVIMENTACAO > --\n\n");
    printf(RESET);
    printf("Essas são as ações disponíveis:\n\n");
    printf(YELLOW);
    printf("1 - Cadastrar MOVIMENTACAO (Create)\n");
    printf("2 - Consultar MOVIMENTACAO (Read)\n");
    printf("3 - Alterar MOVIMENTACAO (Update)\n");
    printf("4 - Deletar MOVIMENTACAO (Delete)\n");
    printf("0 - Sair\n");
    printf(RESET);
    printf("\n------------------------------\n");

    printf("Digite o número da opção desejada: ");
    leitura = scanf("%d", popcao);

    if(leitura!=1 || (*popcao)<0 || (*popcao)>4){
        do{
            limpatela();
            printf(BLUE);
            printf("-- < CRUD MOVIMENTACAO > --\n\n");
            printf(RESET);
            printf("Essas são as ações disponíveis:\n\n");
            printf(YELLOW);
            printf("1 - Cadastrar MOVIMENTACAO (Create)\n");
            printf("2 - Consultar MOVIMENTACAO (Read)\n");
            printf("3 - Alterar MOVIMENTACAO (Update)\n");
            printf("4 - Deletar MOVIMENTACAO (Delete)\n");
            printf("0 - Sair\n");
            printf(RESET);
            printf("\n------------------------------\n");
            printf("Opção inválida! Digite novamente: ");
            limpabuffer();
            leitura = scanf("%d", popcao);
        } while(leitura!=1 || (*popcao)<0 || (*popcao)>4);
    }

    return;
}