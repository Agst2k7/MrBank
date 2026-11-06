//verifique compile.txt para compilar o programa corretamente

#include <stdio.h>

#include "./authentification/auth.h"
#include "./front/CLI.h"
#include "./encrypt/encryption.h"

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
        clearScr();
        if(logged == 0){ page = LOGIN_PAGE; }

        switch (page)
        {
            case LOGIN_PAGE:
                printLoginPage();
                scanf("%d", &inputInt);
                clearScr();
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