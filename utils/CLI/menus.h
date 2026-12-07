#ifndef MENUS_H
#define MENUS_H

void LoginCLI(int* popcao);
void MenuInicial(int* popcao, struct USUARIO *admin_logado);
void MenuCRUDusuario(int* popcao);
void MenuCRUDconta(int* popcao);
void MenuCRUDmovimentacao(int* popcao);

#endif