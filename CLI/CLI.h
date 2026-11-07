#ifndef CLI_H
#define CLI_H

#include <stdlib.h>
#include "./structs/USUARIO.h"

void clearScr();

void pressEnterToContinue(void);

void printMrBank();

void printLogo();

void printLoginPage();

void printMainMenu(void);

void showUser(const struct USUARIO *user);

#endif