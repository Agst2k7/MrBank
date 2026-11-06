#include "./inputs.h"

int get_str(char *var, const int max_size){
    char input[max_size];

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1;
    }

    char *newline = strchr(input, '\n'); //procura quebra de linha (retorna um ponteiro para o char desejado caso encontre)

    //limpeza do buffer
    if (newline == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }

    *newline = '\0'; //troca o \n por \0

    memcpy(var, input, strlen(input)+1); //copia a string para a variavel passada como parametro

    return 0;
}

