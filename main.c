//verifique compile.txt para compilar o programa corretamente

#include <stdio.h>

#include "./database/db.h"
#include "./authentification/auth.h"

typedef enum{
    LOGIN_PAGE,
    MAIN_MENU,
    EXIT
}PAGE;

int main(){

    int logged = 0;

    PAGE page = LOGIN_PAGE;

    int inputInt;

    while(1){
        if(logged == 0){ page = LOGIN_PAGE; }
        switch (page)
        {
            case LOGIN_PAGE:
                puts("Login\n");
                puts("[1]-Entrar\n[0]-Sair");
                scanf("%d", &inputInt);
                if(inputInt == 0){ return 0; }
                else{
                    login(&logged);
                    if(logged == 1){ page = MAIN_MENU; }
                }
                break;
        
            case MAIN_MENU:
                puts("Menu principal\n");
                puts("[0]-Encerrar sessão\n");
                scanf("%d", &inputInt);
                if(inputInt == 0){ logged = 0; }
                break;


            case EXIT:
                return 0;
        
            default:
                break;
            }
    }
      
}