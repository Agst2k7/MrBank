//RESPONSAVEL PELA PARTE GRÁFICA 'FRONTEND'

#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

#include "CLI.h"

#include <stdio.h>

void clearScr(){
    #ifdef _WIN32
        system("cls");
        printf("\033[0m");   
        printf("\033[2J");   
        printf("\033[H");  
    #elif defined(__linux__)
        system("clear");
        printf("\033[0m");   
        printf("\033[2J");  
        printf("\033[H");   
    #else
        printf("\033[0m\033[2J\033[H");
    #endif
}

void pressEnterToContinue(void){
    printf("\nPress Enter to continue...");
    fflush(stdout);

    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void printLogo() {
    printf(GREEN);
    printf(" __       __            _______                       __       \n");
    printf("/  \\     /  |          /       \\                     /  |      \n");
    printf("$$  \\   /$$ |  ______  $$$$$$$  |  ______   _______  $$ |   __ \n");
    printf("$$$  \\ /$$$ | /      \\ $$ |__$$ | /      \\ /       \\ $$ |  /  |\n");
    printf("$$$$  /$$$$ |/$$$$$$  |$$    $$<  $$$$$$  |$$$$$$$  |$$ |_/$$/ \n");
    printf("$$ $$ $$/$$ |$$ |  $$/ $$$$$$$  | /    $$ |$$ |  $$ |$$   $$<  \n");
    printf("$$ |$$$/ $$ |$$ |      $$ |__$$ |/$$$$$$$ |$$ |  $$ |$$$$$$  \\ \n");
    printf("$$ | $/  $$ |$$ |      $$    $$/ $$    $$ |$$ |  $$ |$$ | $$  |\n");
    printf("$$/      $$/ $$/       $$$$$$$/   $$$$$$$/ $$/   $$/ $$/   $$/ \n");
    printf("                                                               \n");
    printf("                                                               \n");
    printf(RESET);
}

void printLoginPage(){
    clearScr();
    printLogo();
    puts("Login\n");
    puts("[1]-Entrar\n[0]-Sair");
};

void printMainMenu(void){
    clearScr();

    puts(BLUE"===========================");
    puts(YELLOW"\nMENU PRINCIPAL\n");
    puts(BLUE"==========================="RESET);

    puts(YELLOW"[1]- Listar usuários ");
    puts("[2]- Listar contas ");
    puts("[3]- Listar movimentações\n");
    puts("[4]- Consultar usuário ");
    puts("[5]- Consultar conta ");
    puts("[6]- Consultar movimentações\n");
    puts("[7]- Editar usuário ");
    puts("[8]- Editar conta ");
    puts("[9]- Editar movimentação\n");
    puts("[10]- Criar usuário ");
    puts("[11]- Criar conta ");
    puts("[12]- Criar movimentação\n");
    puts("[13]- Deletar usuário ");
    puts("[14]- Deletar conta ");
    puts("[15]- Deletar movimentação\n");
    puts("[0]- Encerrar sessão\n"RESET);
    puts("Escolha uma opção:\n");
}

