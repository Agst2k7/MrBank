#ifndef USUARIO_H
#define USUARIO_H

#define MAX_USUARIOS 5

typedef struct{
    int ID;
    char nome[256];
    char cpf[12];
    char telefone[12];

    short int isAdmin;
    unsigned char hash_senha[1000];
} USUARIO;

typedef struct{
    USUARIO usuario[MAX_USUARIOS];
    int total_usuarios;
    int ID_atual_usuarios;
} BANCO_USUARIOS;

void Inicializar_Banco_Usuarios(BANCO_USUARIOS* banco_usuarios);
int BuscaIndiceUsuarioPorID(const BANCO_USUARIOS* banco_usuarios, const int* ID);
void CadastrarUsuario(BANCO_USUARIOS* banco_usuarios, const int max_usuarios);
void ConsultarUsuario(const BANCO_USUARIOS* banco_usuarios);


#endif