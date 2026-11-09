#ifndef CLI_H
#define CLI_H

#include <stdlib.h>
#include "../utils/structs/usuario.h"

#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

void clearScr();

void pressEnterToContinue(void);

void printMrBank();

void printLogo();

void printLoginPage();

void printMainMenu(void);

void showUser(const struct USUARIO *user);

void structMenu(void);

#endif