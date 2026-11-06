//RESPONSAVEL PELA PARTE GRÁFICA 'FRONTEND'

#include "CLI.h"

#include <stdio.h>

void clearScr(){
    #ifdef _WIN32
        system("cls");
    #elif defined(__linux__)
        system("clear");
    #else
        printf("\033[2J\033[H");
    #endif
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