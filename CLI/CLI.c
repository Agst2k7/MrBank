//RESPONSAVEL PELA PARTE GRÁFICA 'FRONTEND'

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
}

void printLoginPage(){
    clearScr();
    printLogo();
    puts("Login\n");
    puts("[1]-Entrar\n[0]-Sair");
};

void printMainMenu(void){
    clearScr();

    puts("===========================");
    puts("\nMENU PRINCIPAL\n");
    puts("===========================");

    puts("[1]- Listar usuários\n");
    puts("[2]- Listar contas\n");
    puts("[3]- Listar movimentações\n");
    puts("[0]- Encerrar sessão\n");
    puts("Escolha uma opção:\n");
}

void showUser(const struct USUARIO *user){
    clearScr();
    printf("ID: %d\n", user->ID);
    printf("Nome: %s\n", user->nome);
    printf("Telefone: %s\n", user->telefone);
    printf("Nome: %s\n", user->cpf);
}
