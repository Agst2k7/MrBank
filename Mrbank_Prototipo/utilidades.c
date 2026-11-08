#include <stdio.h>
#include <stdlib.h>
#include "utilidades.h"

void limpabuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void limpatela(){
    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #else
        system("clear");
    #endif
}

void aperteENTER(){
    limpabuffer();
    printf("\nPressione ENTER para retornar...");
    limpabuffer();
}