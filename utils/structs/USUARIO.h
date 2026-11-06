#ifndef USUARIO_H
#define USUARIO_H

#define TAM_MAX_NOME 256
#define TAM_MAX_SENHA 1000

typedef struct{
    int ID;
    char nome[TAM_MAX_NOME];
    char cpf[11];
    char telefone[12];
    
    short int isAdmin;
    unsigned char hash_senha[TAM_MAX_SENHA];
} USUARIO;

int BuscaIndiceUsuarioPorID(const USUARIO* pUsuario, const int* ID, const int* nElementos);

#endif