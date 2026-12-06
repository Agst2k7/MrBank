#ifndef USUARIO_H
#define USUARIO_H

#include "../encrypt/hash.h"

struct BANCO_CONTAS;

struct USUARIO{
    int ID;
    char nome[256];
    char cpf[12];
    char telefone[12];

    short int isAdmin;
    struct Hash hash_pwd;
};

struct BANCO_USUARIOS{
    struct USUARIO* usuario;
    int total_usuarios;
    int ID_atual_usuarios;
    unsigned int tamanho_vetor;
};

void criarDefaultAdmin(struct BANCO_USUARIOS* banco);

void Inicializar_Banco_Usuarios(struct BANCO_USUARIOS* banco_usuarios, int* banco_existe);
void Salvar_Banco_Usuarios(const struct BANCO_USUARIOS* banco_usuarios);

int BuscaIndiceUsuarioPorID(const struct BANCO_USUARIOS* banco_usuarios, const int* ID_Desejado);
int UsuarioTemConta(const struct BANCO_CONTAS* banco_contas, const int* ID_Desejado);

void CadastrarUsuario(struct BANCO_USUARIOS* banco_usuarios);
void ConsultarUsuario(const struct BANCO_USUARIOS* banco_usuarios);
void AlterarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas);
void DeletarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas);

void MostrarUsuarios(const struct BANCO_USUARIOS* banco_usuarios);

int ValidarNomeUsuario(char* pNomeUsuario);
int ValidarCPF(const char *pCPF, const struct BANCO_USUARIOS* banco_usuarios);
int ValidarTelefone(const char *pTelefone, const struct BANCO_USUARIOS* banco_usuarios);

#endif