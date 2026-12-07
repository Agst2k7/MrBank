
#include "auth.h"

// PWD = PASSWORD
int authUser(const struct USUARIO *user, const char *pwd_input){
    unsigned char result[32];

    stringToSHA256_SALT(pwd_input, user->hash_pwd.salt, result);

    return !memcmp(user->hash_pwd.hash, result, 32);
}

struct USUARIO* findUserToLogin(
    struct BANCO_USUARIOS *banco,
    char *username,
    int *id
)
{
    for(size_t i = 0; i < banco->total_usuarios; ++i){
        if(
            !strcmp(username, banco->usuario[i].nome) &&
            *id == banco->usuario[i].ID
        ){
            return &banco->usuario[i];
        }
    }

    return NULL;
}

int auth(struct BANCO_USUARIOS *banco, struct USUARIO **admin_logado)
{
    char input_username[256];
    char input_pwd[1000];
    int input_ID;

    limpatela();
    puts("Username:");
    fgets(input_username, sizeof(input_username), stdin);

    // Remove o '\n' inserido pelo fgets
    input_username[strcspn(input_username, "\n")] = '\0';

    limpatela();
    puts("ID:");
    scanf("%d", &input_ID);
    limpabuffer();

    limpatela();
    puts("Senha:" BG_WHITE WHITE);
    scanf("%999s", input_pwd);
    puts(RESET);
    limpabuffer();

    struct USUARIO *selected_user = findUserToLogin(
        banco,
        input_username,
        &input_ID
    );

    if(selected_user == NULL){
        return 0;
    }

    if(authUser(selected_user, input_pwd)){
        *admin_logado = selected_user;
        return 1;
    }

    return 0;
}

void login(struct BANCO_USUARIOS *banco, struct USUARIO **admin_logado){
    int tries = 0;

    while(1){
        ++tries;

        if((tries % 3)== 0){
            for(int i=tries; i>0; --i){
                limpatela();
                printf("Tente novamente em %d segundos.\n", i);
                sleep(1);
            }
        }

            if(auth(banco, admin_logado)){
                limpatela();
                puts(GREEN"Acesso liberado."RESET);
                sleep(2);
                break;
            }
            sleep(1);
            limpatela();
            puts(RED"Acesso Negado."RESET);
            sleep(2);
        }
}