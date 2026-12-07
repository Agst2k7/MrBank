#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "../utilidades/utilidades.h"
#include "movimentacao.h"
#include "conta.h"
#include "usuario.h"
#include "../encrypt/encryption.h"

void criarDefaultAdmin(struct BANCO_USUARIOS* banco){
    struct USUARIO user = {0};

    user.isAdmin = 1;
    user.ID = 0;

    strcpy(user.cpf, "00000000000");
    strcpy(user.telefone, "00000000000");
    strcpy(user.nome, "admin");

    char input[] = "admin";
    unsigned char salt[16];
    unsigned char hash[32];

    generateSalt(salt);
    stringToSHA256_SALT(input, salt, hash);

    memcpy(user.hash_pwd.salt, salt, 16);
    memcpy(user.hash_pwd.hash, hash, 32);

    banco->usuario[banco->total_usuarios] = user;

    banco->total_usuarios++;
    banco->ID_atual_usuarios = 1;
}

void Inicializar_Banco_Usuarios(struct BANCO_USUARIOS* banco_usuarios, int* banco_existe){
    if(banco_usuarios != NULL){
        banco_usuarios->total_usuarios = 0;
        banco_usuarios->ID_atual_usuarios = 1;
        FILE* bin_banco_usuarios = fopen("./data/banco_usuarios.bin", "rb");

        if(bin_banco_usuarios == NULL){
            int opcao = 0;
            limpatela();
            printf("ERRO AO ABRIR O BANCO DE USUARIOS!\n");
            printf("\nDeseja tentar criar o arquivo? (caso ja exista, seus dados e relacionados serao apagados!)\n");
            printf("(1) - Sim || (*) - Nao [digite outra opcao]\n");
            scanf("%d", &opcao);

            if(opcao == 1){
                bin_banco_usuarios = fopen("./data/banco_usuarios.bin", "wb");
                if(bin_banco_usuarios == NULL){
                    limpatela();
                    printf("ERRO AO TENTAR CRIAR O BANCO DE USUARIOS!\n");
                    exit(10);
                }
                else{
                    if((fwrite(&(banco_usuarios->total_usuarios), sizeof(int), 1, bin_banco_usuarios) != 1) || (fwrite(&(banco_usuarios->ID_atual_usuarios), sizeof(int), 1, bin_banco_usuarios) != 1)){
                        limpatela();
                        printf("ERRO NA ESCRITA INICIAL DO TOTAL E ID DE USUARIOS!\n");
                        exit(12);
                    }
                    fclose(bin_banco_usuarios);
                    remove("./data/banco_contas.bin");
                    remove("./data/banco_movimentacoes.bin");
                    bin_banco_usuarios = fopen("./data/banco_usuarios.bin", "rb");
                    *banco_existe = 0;
                }
            }
            else{
                limpatela();
                printf("PROGRAMA ENCERRADO!\n");
                exit(11);
            }

            if(bin_banco_usuarios == NULL){
                limpatela();
                printf("ERRO NOVAMENTE AO ABRIR O BANCO DE USUARIOS!\n");
                exit(5);
            }
        }

        if((fread(&(banco_usuarios->total_usuarios), sizeof(int), 1, bin_banco_usuarios) != 1) || (fread(&(banco_usuarios->ID_atual_usuarios), sizeof(int), 1, bin_banco_usuarios) != 1)){
            limpatela();
            printf("ERRO NA LEITURA INICIAL DO TOTAL E ID DE USUARIOS!\n");
            exit(13);
        }

        banco_usuarios->tamanho_vetor = (banco_usuarios->total_usuarios) + 5;

        struct USUARIO* ponteiro_temp = (struct USUARIO*) malloc((banco_usuarios->tamanho_vetor) * sizeof(struct USUARIO));

        if(ponteiro_temp == NULL){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL ALOCAR MEMORIA PARA USUARIOS!\n");
            exit(1);
        }
        else{
            banco_usuarios->usuario = ponteiro_temp;
            if(banco_usuarios->total_usuarios > 0){
                if((fread(banco_usuarios->usuario, sizeof(struct USUARIO), banco_usuarios->total_usuarios, bin_banco_usuarios)) != banco_usuarios->total_usuarios){
                    limpatela();
                    printf("ERRO! NAO FOI POSSIVEL CARREGAR A QUANTIDADE CORRETA DE USUARIOS!\n");
                    exit(6);
                }
            }

        }

        fclose(bin_banco_usuarios);
    }

    return;
}

int BuscaIndiceUsuarioPorID(const struct BANCO_USUARIOS* banco_usuarios, const int* ID_Desejado){
    for(int i=0; i<(banco_usuarios->total_usuarios); i++){
        if((banco_usuarios->usuario+i)->ID == (*ID_Desejado)){
            return i;
        }
    }

    return -1;
}

int UsuarioTemConta(const struct BANCO_CONTAS* banco_contas, const int* ID_Desejado){
    for(int i=0; i<(banco_contas->total_contas); i++){
        if(((banco_contas->contas+i)->ID_Usuario) == (*ID_Desejado)){
            return 1;
        }
    }

    return 0;
}

int ValidarNomeUsuario(char* pNomeUsuario){
    for(int i=0; *(pNomeUsuario+i) != '\0'; i++){
        if(((*(pNomeUsuario+i)) < 'A' || (*(pNomeUsuario+i)) > 'Z') && ((*(pNomeUsuario+i)) < 'a' || (*(pNomeUsuario+i)) > 'z') && ((*(pNomeUsuario+i)) != ' ')){
            return 0;
        }
    }
    
    return 1;
}

int ValidarCPF(const char *pCPF, const struct BANCO_USUARIOS* banco_usuarios){
    int digitos=0, digitos_iguais=1;
    int D1, D2;
    int soma=0, resto=0;

    // Tamanho e Composição CPF
    for(int i=0; *(pCPF+i) != '\0'; i++){
        if((*(pCPF+i)) < '0' || (*(pCPF+i)) > '9'){
        return 0;
        }
        digitos++;
    }
    if(digitos != 11){
        return 0;
    }

    // Digitos iguais do CPF
    for(int i=1; i<11; i++){
        if((*(pCPF+i)) != (*(pCPF))){
            break;
        }
        digitos_iguais++;
    }
    if(digitos_iguais == 11){
        return 0;
    }

    // D1 válido
    for(int i=0; i<9; i++){
        soma += ((*(pCPF+i)) - '0') * (10 - i);
    }
    resto = soma % 11;
    if(resto == 0 || resto == 1){
        D1 = 0;
    }
    else{
        D1 = 11 - resto;
    }
    if(D1 != (*(pCPF+9)) - '0'){
        return 0;
    }

    // D2 válido
    soma = 0;
    for(int i=0; i < 10; i++){
        soma += ((*(pCPF+i)) - '0') * (11 - i);
    }
    resto = soma % 11;
    if(resto == 0 || resto == 1){
        D2 = 0;
    }
    else{
        D2 = 11 - resto;
    }
    if(D2 != (*(pCPF+10)) - '0'){
        return 0;
    }

    // Verifica se não há outros CPFs iguais cadastrados
    for(int i=0; i<(banco_usuarios->total_usuarios); i++){
        if(strcmp((pCPF), ((banco_usuarios->usuario+i)->cpf)) == 0){
            return 0;
        }
    }
    return 1;
}

int ValidarTelefone(const char *pTelefone, const struct BANCO_USUARIOS* banco_usuarios){
    int digitos = 0;

    // Tamanho e Composição Telefone
    for(int i=0; (*(pTelefone+i)) != '\0'; i++){
        if((*(pTelefone+i)) < '0' || (*(pTelefone+i)) > '9'){
            return 0;
        }
        digitos++;
    }
    if(digitos != 11){
        return 0;
    }
    if((*(pTelefone+2)) != '9'){
        return 0;
    }

    // Verifica se não há outros Telefones iguais cadastrados
    for(int i=0; i<(banco_usuarios->total_usuarios); i++){
        if(strcmp(pTelefone, (banco_usuarios->usuario+i)->telefone) == 0){
            return 0;
        }
    }

    return 1;
}

void CadastrarUsuario(struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    int i = (banco_usuarios->total_usuarios);
    struct USUARIO* usuario_atual = (banco_usuarios->usuario+i);

    // Valida o Nome
    while(1){
        limpabuffer();
        printf("Digite o nome do usuario (sem acentos e numeros): ");
        scanf(" %255[^\n]", usuario_atual->nome);
        limpatela();
        if(ValidarNomeUsuario(usuario_atual->nome)){
            break;
        }
        else{
            printf("Nome invalido! Digite novamente seguindo as normas exigidas.\n");
        }
    }

    // Valida o CPF
    while(1){
        limpabuffer();
        printf("Digite o CPF do usuario (apenas numeros): ");
        scanf(" %11s", usuario_atual->cpf);
        limpatela();
        if(ValidarCPF(usuario_atual->cpf, banco_usuarios)){
            break;
        }
        else{
            printf("CPF invalido! Digite novamente seguindo as normas exigidas.\n");
        }
    }

    // Valida o Telefone
    while(1){
        limpabuffer();
        printf("Digite o telefone do usuario (apenas numeros e no formato YY9XXXXXXXX [Y simboliza os digitos do DDD]): ");
        scanf(" %11s", usuario_atual->telefone);
        limpatela();
        if(ValidarTelefone(usuario_atual->telefone, banco_usuarios)){
            break;
        }
        else{
            printf("Telefone invalido! Digite novamente seguindo as normas exigidas.\n");
        }
    }

    // Valida o isAdmin
    limpabuffer();
    short int isAdmin_temp;
    while(1){
        printf("Tipo de usuario:\n(0) - Cliente || (1) - Gerente\nDigite o tipo de usuario: ");
        int LeituraValida = scanf("%hd", &isAdmin_temp);
        limpatela();
        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(isAdmin_temp != 0 && isAdmin_temp != 1){
            printf("Tipo inexistente! Digite novamente.\n");
            limpabuffer();
        }
        else{
            break;
        }
    }
    (usuario_atual->isAdmin) = isAdmin_temp;

    // Cadastro senha caso usuario = gerente
    if((usuario_atual->isAdmin) == 1){
        char temp[999];
        limpabuffer();
        printf("Digite a senha do gerente: ");
        scanf(" %999s", temp);
        generateSalt(usuario_atual->hash_pwd.salt);
        stringToSHA256_SALT(temp, usuario_atual->hash_pwd.salt, usuario_atual->hash_pwd.hash);
    }

    usuario_atual->ID = banco_usuarios->ID_atual_usuarios;
    (banco_usuarios->ID_atual_usuarios)++;

    (banco_usuarios->total_usuarios)++;

    if((banco_usuarios->total_usuarios) == (banco_usuarios->tamanho_vetor)){
        struct USUARIO* ponteiro_temp = (struct USUARIO*) realloc(banco_usuarios->usuario, ((banco_usuarios->tamanho_vetor)+5) * sizeof(struct USUARIO));

        if(ponteiro_temp == NULL){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL AUMENTAR O NUMERO DE USUARIOS!\n");
            exit(2);
        }
        else{
            banco_usuarios->usuario = ponteiro_temp;
            banco_usuarios->tamanho_vetor += 5;
        }
    }

    limpatela();
    aperteENTER();
    return;
}

void ConsultarUsuario(const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_usuarios->total_usuarios) == 0){
        printf("Nao ha usuarios registrados.");
        aperteENTER();
        return;
    }
    // Valida a leitura do ID desejado
    limpabuffer();
    int ID_Desejado;
    while(1){
        printf("Digite o ID do USUARIO que deseja CONSULTAR (apenas numeros positivos | digite um negativo para encerrar): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(ID_Desejado < 0){
            printf("Numero negativo digitado.");
            aperteENTER();
            return;
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);

    if(i != -1){
        limpatela();
        const struct USUARIO* usuario_escolhido = (banco_usuarios->usuario+i);

        printf("ID do Usuario: %d\n", usuario_escolhido->ID);
        printf("Nome do Usuario: %s\n", usuario_escolhido->nome);
        printf("CPF do Usuario: %s\n", usuario_escolhido->cpf);
        printf("Telefone do Usuario: %s\n", usuario_escolhido->telefone);

        if(usuario_escolhido->isAdmin == 0){
            printf("Tipo de Usuario: Cliente\n");
        }
        else{
            printf("Tipo de Usuario: Gerente\n");
        }

       aperteENTER();
    }

    else{
        limpatela();
        printf("Usuario nao encontrado.");
        aperteENTER();
    }

    return;
}

void AlterarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas){
    limpatela();
    if((banco_usuarios->total_usuarios) == 0){
        printf("Nao ha usuarios registrados.");
        aperteENTER();
        return;
    }
    // Valida a leitura do ID desejado
    limpabuffer();
    int ID_Desejado;
    while(1){
        printf("Digite o ID do USUARIO que deseja ALTERAR (apenas numeros positivos | digite um negativo para encerrar): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(ID_Desejado < 0){
            printf("Numero negativo digitado.");
            aperteENTER();
            return;
        }
        else if(ID_Desejado == 0){
            printf("Erro! Nao e permitido alterar o admin padrao!\n");
            aperteENTER();
            return;
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);
    if(i != -1){
        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            limpatela();
            printf("Nao e permitido alterar dados de USUARIOS com conta ativa.");
            aperteENTER();
            return;
        }
        else{
            int opcao;
            struct USUARIO* usuario_escolhido = (banco_usuarios->usuario+i);
            do{
                limpatela();
                limpabuffer();

                printf("Dados atuais do Usuario de ID < %d >:\n", usuario_escolhido->ID);
                printf("Nome do Usuario: %s\n", usuario_escolhido->nome);
                printf("CPF do Usuario: %s\n", usuario_escolhido->cpf);
                printf("Telefone do Usuario: %s\n", usuario_escolhido->telefone);

                if(usuario_escolhido->isAdmin == 0){
                    printf("Tipo de Usuario: Cliente\n");
                }
                else{
                    printf("Tipo de Usuario: Gerente\n");
                }
                printf("\nCampos disponiveis para alteracao:\n");
                printf("(1) - Nome || (2) - CPF || (3) - Telefone || (4) - Tipo de Usuario || (*) - Sair (Digite outra opcao)\nDigite a opcao desejada: ");
                int leitura = scanf("%d", &opcao);
                if(leitura != 1){
                    limpatela();
                    aperteENTER();
                    return;
                }
                limpatela();
                switch(opcao){
                    case 1:
                    // Valida o Nome
                    while(1){
                        printf("Digite o novo nome do usuario (sem acentos e numeros): ");
                        limpabuffer();
                        scanf(" %255[^\n]", usuario_escolhido->nome);
                        limpatela();
                        if(ValidarNomeUsuario(usuario_escolhido->nome)){
                            break;
                        }
                        else{
                            printf("Nome invalido! Digite novamente seguindo as normas exigidas.\n");
                        }
                    }
                    break;

                    case 2:
                    // Valida o CPF
                    char cpf_antigo[12];
                    char cpf_temp[12];
                    strcpy(cpf_antigo, usuario_escolhido->cpf);
                    while(1){
                        printf("Digite o novo CPF do usuario (apenas numeros): ");
                        limpabuffer();
                        scanf(" %11s", cpf_temp);
                        limpatela();
                        if((ValidarCPF(cpf_temp, banco_usuarios)) || ((strcmp(cpf_antigo, cpf_temp)) == 0)){
                            break;
                        }
                        else{
                            printf("CPF invalido! Digite novamente seguindo as normas exigidas.\n");
                        }
                    }
                    strcpy(usuario_escolhido->cpf, cpf_temp);
                    break;

                    case 3:
                    // Valida o Telefone
                    char telefone_antigo[12];
                    char telefone_temp[12];
                    strcpy(telefone_antigo, usuario_escolhido->telefone);
                    while(1){
                        printf("Digite o novo telefone do usuario (apenas numeros e no formato YY9XXXXXXXX [Y simboliza os digitos do DDD]): ");
                        limpabuffer();
                        scanf(" %11s", telefone_temp);
                        limpatela();
                        if((ValidarTelefone(telefone_temp, banco_usuarios)) || ((strcmp(telefone_antigo, telefone_temp) == 0))){
                            break;
                        }
                        else{
                            printf("Telefone invalido! Digite novamente seguindo as normas exigidas.\n");
                        }
                    }
                    strcpy(usuario_escolhido->telefone, telefone_temp);
                    break;

                    case 4:
                    limpabuffer();
                    // Valida o isAdmin
                    short int isAdmin_temp;
                    while(1){
                        printf("Tipo de usuario:\n(0) - Cliente || (1) - Gerente\nDigite o tipo de usuario: ");
                        int LeituraValida = scanf("%hd", &isAdmin_temp);
                        limpatela();
                        if(LeituraValida != 1){
                            printf("Erro! Digite apenas numeros.\n");
                            limpabuffer();
                        }
                        else if(isAdmin_temp != 0 && isAdmin_temp != 1){
                            printf("Tipo inexistente! Digite novamente.\n");
                            limpabuffer();
                        }
                        else{
                            break;
                        }
                    }
                    short int isAdmin_antigo = usuario_escolhido->isAdmin;
                    usuario_escolhido->isAdmin = isAdmin_temp;

                    // Cadastro senha caso usuario = gerente
                    if((usuario_escolhido->isAdmin) == 1 && isAdmin_antigo != (usuario_escolhido->isAdmin)){
                        char temp[999];
                    limpabuffer();
                    printf("Digite a senha do gerente: ");
                    scanf(" %999s", temp);
                    generateSalt(usuario_escolhido->hash_pwd.salt);
                    stringToSHA256_SALT(temp, usuario_escolhido->hash_pwd.salt, usuario_escolhido->hash_pwd.hash);
                    }
                    break;

                    default:
                    limpatela();
                    aperteENTER();
                    break;

                }

            } while(opcao >= 1 && opcao <= 4);
        }
    }
    
    else{
        limpatela();
        printf("Usuario nao encontrado.");
        aperteENTER();
        return;
    }

    return;
}





void DeletarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas){
    limpatela();
    if((banco_usuarios->total_usuarios) == 0){
        printf("Nao ha usuarios registrados.");
        aperteENTER();
        return;
    }
    // Valida a leitura do ID desejado
    limpabuffer();
    int ID_Desejado;
    while(1){
        printf("Digite o ID do USUARIO que deseja DELETAR (apenas numeros positivos | digite um negativo para encerrar): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpatela();

        if(LeituraValida != 1){
            printf("Erro! Digite apenas numeros.\n");
            limpabuffer();
        }
        else if(ID_Desejado < 0){
            printf("Numero negativo digitado.");
            aperteENTER();
            return;
        }
        else if(ID_Desejado == 0){
            printf("Erro! Nao e permitido deletar o admin padrao!\n");
            aperteENTER();
            return;
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);
    if(i != -1){
        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            limpatela();
            printf("Nao e permitido deletar USUARIOS com conta ativa.");
            aperteENTER();
            return;
        }
        
        else{
            limpabuffer();
            limpatela();

            struct USUARIO* usuario_escolhido = (banco_usuarios->usuario+i);

            printf("Dados do Usuario de ID < %d > -\n", usuario_escolhido->ID);
            printf("Nome do Usuario: %s\n", usuario_escolhido->nome);
            printf("CPF do Usuario: %s\n", usuario_escolhido->cpf);
            printf("Telefone do Usuario: %s\n", usuario_escolhido->telefone);

            if(usuario_escolhido->isAdmin == 0){
                printf("Tipo de Usuario: Cliente\n");
            }
            else{
                printf("Tipo de Usuario: Gerente\n");
            }

            printf("\nTEM CERTEZA QUE DESEJA DELETAR ESSE USUARIO?\n");
            printf("(1) - Sim; deletar e sair || (*) - Nao; cancelar e sair (Digite outra opcao)\n\nDigite a opcao desejada: ");
            int opcao;
            int leitura = scanf("%d", &opcao);
            if(leitura != 1){
                limpatela();
                aperteENTER();
                return;
            }
            if(opcao == 1){
                for(int j=i; j<((banco_usuarios->total_usuarios) - 1); j++){
                    *(banco_usuarios->usuario+j) = *(banco_usuarios->usuario+j+1);
                }
                if((banco_usuarios->total_usuarios) > 0){
                    (banco_usuarios->total_usuarios)--;
                }

                int espacos_vazios = ((banco_usuarios->tamanho_vetor) - (banco_usuarios->total_usuarios));
                if(espacos_vazios > 5){
                    struct USUARIO* ponteiro_temp = (struct USUARIO*) realloc(banco_usuarios->usuario, ((banco_usuarios->total_usuarios)+5) * sizeof(struct USUARIO));

                    if(ponteiro_temp == NULL){
                        limpatela();
                        printf("ERRO! NAO FOI POSSIVEL REALOCAR O BANCO DE USUARIOS!\n");
                        exit(3);
                    }
                    else{
                        banco_usuarios->usuario = ponteiro_temp;
                        banco_usuarios->tamanho_vetor = ((banco_usuarios->total_usuarios) + 5);
                    }
                }
                limpatela();
                printf("Usuario deletado.");
                aperteENTER();
                return;
            }
            else{
                limpatela();
                printf("Acao cancelada.");
                aperteENTER();
                return;
            }
            
        }
    }

    else{
        limpatela();
        printf("Usuario nao encontrado.");
        aperteENTER();
        return;
    }

    return;
}

void MostrarUsuarios(const struct BANCO_USUARIOS* banco_usuarios){
    limpatela();
    if((banco_usuarios->total_usuarios) > 0){
        const struct USUARIO* usuario_atual = banco_usuarios->usuario;

        for(int i=0; i<(banco_usuarios->total_usuarios); i++){
            printf("ID do Usuario: %d\n", (usuario_atual+i)->ID);
            printf("Nome do Usuario: %s\n", (usuario_atual+i)->nome);
            printf("CPF do Usuario: %s\n", (usuario_atual+i)->cpf);
            printf("Telefone do Usuario: %s\n", (usuario_atual+i)->telefone);

            if((usuario_atual+i)->isAdmin == 0){
                printf("Tipo de Usuario: Cliente\n\n");
            }
            else{
                printf("Tipo de Usuario: Gerente\n\n");
            }
        }

        aperteENTER();
            
    }

    else{
        limpatela();
        printf("Nao ha usuarios em nosso banco de dados.");
        aperteENTER();
    }

    return;
}

void Salvar_Banco_Usuarios(const struct BANCO_USUARIOS* banco_usuarios){
    FILE* bin_banco_usuarios = fopen("./data/banco_usuarios.bin", "wb");

    if(bin_banco_usuarios == NULL){
        limpatela();
        printf("ERRO AO ABRIR O BANCO DE USUARIOS!\n");
        exit(5);
    }

    if((fwrite(&(banco_usuarios->total_usuarios), sizeof(int), 1, bin_banco_usuarios) != 1) || (fwrite(&(banco_usuarios->ID_atual_usuarios), sizeof(int), 1, bin_banco_usuarios) != 1)){
        limpatela();
        printf("ERRO NA ESCRITA FINAL DO TOTAL E ID DE USUARIOS!\n");
        exit(14);
    }

    if((banco_usuarios->total_usuarios) > 0){
        if((fwrite(banco_usuarios->usuario, sizeof(struct USUARIO), banco_usuarios->total_usuarios, bin_banco_usuarios)) != banco_usuarios->total_usuarios){
            limpatela();
            printf("ERRO! NAO FOI POSSIVEL SALVAR A QUANTIDADE CORRETA DE USUARIOS!\n");
            exit(7);
        }
    }

    fclose(bin_banco_usuarios);
    return;
}