#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../utilitades/UTILIDADES.h"
#include "MOVIMENTACAO.h"
#include "CONTA.h"
#include "USUARIO.h"
#include "../../CLI/CLI.h"
#include "../encrypt/encryption.h"

void Inicializar_Banco_Usuarios(struct BANCO_USUARIOS* banco_usuarios){
    if(banco_usuarios != NULL){
        banco_usuarios->total_usuarios = 0;
        banco_usuarios->ID_atual_usuarios = 1;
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

    int digitos, digitos_iguais;
    int D1, D2;
    int soma=0, resto=0;

    // Tamanho e Composição CPF
    digitos = 0;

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
    digitos_iguais = 1;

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
    soma = 0;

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

    for(int i=0; i<10; i++){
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
        if(strcmp(pCPF, (banco_usuarios->usuario+i)->cpf) == 0){
            return 0;
        }
    }

    return 1;
}

int ValidarTelefone(const char *pTelefone, const struct BANCO_USUARIOS* banco_usuarios){

    int digitos;

    // Tamanho e Composição Telefone
    digitos = 0;

    for(int i=0; (*(pTelefone+i)) != '\0'; i++){
        if((*(pTelefone+i)) < '0' || (*(pTelefone+i)) > '9'){
            return 0;
        }
        digitos++;
    }

    if(digitos != 11){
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
    if((banco_usuarios->total_usuarios) < MAX_USUARIOS){
        int i = (banco_usuarios->total_usuarios);

        // Valida o Nome
        while(1){
            printf("\nDigite o nome do usuario (sem acentos e numeros): ");
            scanf(" %255[^\n]", (banco_usuarios->usuario+i)->nome);
            if(ValidarNomeUsuario((banco_usuarios->usuario+i)->nome)){
                break;
            }
            else{
                printf("\nNome invalido! Digite novamente seguindo as normas exigidas.");
                pressEnterToContinue();
            }
        }

        // Valida o CPF
        while(1){
            printf("\nDigite o CPF do usuario (apenas numeros): ");
            scanf("%11s", (banco_usuarios->usuario+i)->cpf);
            limpabuffer();
            if(ValidarCPF((banco_usuarios->usuario+i)->cpf, banco_usuarios)){
                break;
            }
            else{
                printf("\nCPF invalido! Digite novamente seguindo as normas exigidas.");
                pressEnterToContinue();
            }
        }

        // Valida o Telefone
        while(1){
            printf("\nDigite o telefone do usuario (apenas numeros e no formato YY9XXXXXXXX [Y simboliza os digitos do DDD]): ");
            scanf(" %11s", (banco_usuarios->usuario+i)->telefone);
            limpabuffer();
            if(ValidarTelefone((banco_usuarios->usuario+i)->telefone, banco_usuarios)){
                break;
            }
            else{
                printf("\nTelefone invalido! Digite novamente seguindo as normas exigidas.");
                pressEnterToContinue();
            }
        }

        // Valida o isAdmin
        short int isAdmin_temp;
        while(1){
            printf("\nTipo de usuario:\n(0) - Cliente || (1) - Gerente\nDigite o tipo de usuario: ");
            int LeituraValida = scanf("%hd", &isAdmin_temp);
            limpabuffer();
            if(LeituraValida != 1){
                printf("\nErro! Digite apenas numeros.");
                pressEnterToContinue();
            }
            else if(isAdmin_temp != 0 && isAdmin_temp != 1){
                printf("\nTipo inexistente! Digite novamente.");
                pressEnterToContinue();
            }
            else{
                break;
            }
        }
        (banco_usuarios->usuario+i)->isAdmin = isAdmin_temp;

        // Cadastro senha caso usuario = gerente
        
        if(((banco_usuarios->usuario+i)->isAdmin) == 1){
            puts("Crie uma senha:\n");
            char temp_senha[1000];
            scanf("%999s", temp_senha);
            limpabuffer();
            stringToSHA256(temp_senha, (banco_usuarios->usuario+i)->hash_senha);
        }
        

        (banco_usuarios->usuario+i)->ID = banco_usuarios->ID_atual_usuarios;
        (banco_usuarios->ID_atual_usuarios)++;

        (banco_usuarios->total_usuarios)++;

        clearScr();
        puts("Usuario criado com sucesso!\n");
    }
    
    else{
        printf("\nMaximo de usuarios atingido! Retornando...\n");
    }

    return;
}

void ConsultarUsuario(const struct BANCO_USUARIOS* banco_usuarios){
    if((banco_usuarios->total_usuarios) == 0){
        printf("\nNao ha usuarios registrados. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID do USUARIO que deseja CONSULTAR (apenas numeros): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpabuffer();

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.");
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);

    if(i != -1){
        printf("\nID do Usuario: %d\n", (banco_usuarios->usuario+i)->ID);
        printf("Nome do Usuario: %s\n", (banco_usuarios->usuario+i)->nome);
        printf("CPF do Usuario: %s\n", (banco_usuarios->usuario+i)->cpf);
        printf("Telefone do Usuario: %s\n", (banco_usuarios->usuario+i)->telefone);

        if((banco_usuarios->usuario+i)->isAdmin == 0){
            printf("Tipo de Usuario: Cliente\n");
        }
        else{
            printf("Tipo de Usuario: Gerente\n");
        }
    }

    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
    }

    return;
}

void AlterarUsuario(struct BANCO_USUARIOS* banco_usuarios, const struct BANCO_CONTAS* banco_contas){
    if((banco_usuarios->total_usuarios) == 0){
        printf("\nNao ha usuarios registrados. Retornando...\n");
        return;
    }
    // Valida a leitura do ID desejado
    int ID_Desejado;
    while(1){
        printf("\nDigite o ID do USUARIO que deseja ALTERAR (apenas numeros): ");

        int LeituraValida = scanf("%d", &ID_Desejado);
        limpabuffer();

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.");
            limpabuffer();
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);
    if(i != -1){
        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            printf("\nNao e permitido alterar dados de USUARIOS com conta ativa.\nRetornando...\n");
            return;
        }
        else{
            int opcao;
            do{
                printf("\n- Dados atuais do Usuario de ID < %d > -\n", (banco_usuarios->usuario+i)->ID);
                printf("Nome do Usuario: %s\n", (banco_usuarios->usuario+i)->nome);
                printf("CPF do Usuario: %s\n", (banco_usuarios->usuario+i)->cpf);
                printf("Telefone do Usuario: %s\n", (banco_usuarios->usuario+i)->telefone);

                if((banco_usuarios->usuario+i)->isAdmin == 0){
                    printf("Tipo de Usuario: Cliente\n");
                }
                else{
                    printf("Tipo de Usuario: Gerente\n");
                }

                printf("\nCampos disponiveis para alteracao:\n");
                printf("(1) - Nome || (2) - CPF || (3) - Telefone || (4) - Tipo de Usuario || (*) - Sair (Digite outra opcao)\nDigite a opcao desejada: ");

                scanf("%d", &opcao);
                limpabuffer();

                switch(opcao){
                    case 1:
                    // Valida o Nome
                    while(1){
                        printf("\nDigite o novo nome do usuario (sem acentos e numeros): ");
                        
                        scanf(" %255[^\n]", (banco_usuarios->usuario+i)->nome);
                        
                        if(ValidarNomeUsuario((banco_usuarios->usuario+i)->nome)){
                            break;
                        }
                        else{
                            printf("\nNome invalido! Digite novamente seguindo as normas exigidas.");
                        }
                    }
                    break;

                    case 2:
                    // Valida o CPF
                    while(1){
                        printf("\nDigite o novo CPF do usuario (apenas numeros): ");
                        
                        scanf("%11s", (banco_usuarios->usuario+i)->cpf);
                        break;
                        limpabuffer();
                        if(ValidarCPF((banco_usuarios->usuario+i)->cpf, banco_usuarios)){
                            break;
                        }
                        else{
                            printf("\nCPF invalido! Digite novamente seguindo as normas exigidas.");
                        }
                    }
                    break;

                    case 3:
                    // Valida o Telefone
                    while(1){
                        printf("\nDigite o novo telefone do usuario (apenas numeros e no formato YY9XXXXXXXX [Y simboliza os digitos do DDD]): ");
                        scanf(" %11s", (banco_usuarios->usuario+i)->telefone);
                        limpabuffer();
                        break;
                        if(ValidarTelefone((banco_usuarios->usuario+i)->telefone, banco_usuarios)){
                            break;
                        }
                        else{
                            printf("\nTelefone invalido! Digite novamente seguindo as normas exigidas.");
                        }
                    }
                    break;

                    case 4:
                    // Valida o isAdmin
                    short int isAdmin_temp;
                    while(1){
                        printf("\nTipo de usuario:\n(0) - Cliente || (1) - Gerente\nDigite o tipo de usuario: ");
                        int LeituraValida = scanf("%hd", &isAdmin_temp);
                        limpabuffer();
                        if(LeituraValida != 1){
                            printf("\nErro! Digite apenas numeros.\n");
                            limpabuffer();
                        }
                        else if(isAdmin_temp != 0 && isAdmin_temp != 1){
                            printf("\nTipo inexistente! Digite novamente.");
                        }
                        else{
                            break;
                        }
                    }
                    (banco_usuarios->usuario+i)->isAdmin = isAdmin_temp;

                    // Cadastro senha caso usuario = gerente
                    if(((banco_usuarios->usuario+i)->isAdmin) == 1){
                        scanf(" %999s", (banco_usuarios->usuario+i)->hash_senha);
                    }
                    printf("Essa alteracao surtira efeito no login apenas apos reiniciar o programa.\n");
                    break;

                    default:
                    printf("\nSaindo...\n");
                    break;

                }

            } while(opcao>=1 && opcao<=4);
        }
    }
    
    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
        return;
    }

    return;
}





void DeletarUsuario(struct BANCO_USUARIOS* banco_usuarios,const struct BANCO_CONTAS* banco_contas){

    if(banco_usuarios->total_usuarios == 0){
        printf("\nNao ha usuarios registrados. Retornando...\n");
        return;
    }

    // Valida a leitura do ID desejado
    int ID_Desejado;

    while(1){
        printf("\nDigite o ID do USUARIO que deseja DELETAR (apenas numeros): ");
        int LeituraValida = scanf("%d", &ID_Desejado);
        limpabuffer();

        if(LeituraValida != 1){
            printf("\nErro! Digite apenas numeros.\n"); 
        }
        else{
            break;
        }
    }

    int i = BuscaIndiceUsuarioPorID(banco_usuarios, &ID_Desejado);

    if(i != -1){

        if(UsuarioTemConta(banco_contas, &ID_Desejado)){
            printf("Nao e permitido deletar USUARIOS com conta ativa.\nRetornando...\n");            
            return;
        }

        else{

            printf("\n- Dados do Usuario de ID < %d > -\n",
                   (banco_usuarios->usuario+i)->ID);

            printf("Nome do Usuario: %s\n",
                   (banco_usuarios->usuario+i)->nome);

            printf("CPF do Usuario: %s\n",
                   (banco_usuarios->usuario+i)->cpf);

            printf("Telefone do Usuario: %s\n",
                   (banco_usuarios->usuario+i)->telefone);

            if((banco_usuarios->usuario+i)->isAdmin == 0){
                printf("Tipo de Usuario: Cliente\n");
            }
            else{
                printf("Tipo de Usuario: Gerente\n");
            }

            printf("\nTEM CERTEZA QUE DESEJA DELETAR ESSE USUARIO?\n");
            printf("(1) - Sim; deletar || (*) - Nao; cancelar\n");
            printf("Digite a opcao desejada: ");

            int opcao = 0;
            if(scanf("%d", &opcao) != 1){
                limpabuffer();
                printf("\nEntrada invalida. Acao cancelada.\n");
                return;
            }

            if(opcao == 1){

                for(int j=i; j<(banco_usuarios->total_usuarios - 1); j++){
                    *(banco_usuarios->usuario+j) =
                    *(banco_usuarios->usuario+j+1);
                }

                banco_usuarios->total_usuarios--;

                printf("Usuario deletado. Saindo...\n");
            }
            else{
                printf("\nAcao cancelada. Saindo...\n");
            }
        }
    }
    else{
        printf("\nUsuario nao encontrado. Retornando...\n");
        return;
    }

    return;
}

void MostrarUsuarios(const struct BANCO_USUARIOS* banco_usuarios){
    if((banco_usuarios->total_usuarios) > 0){
        for(int i=0; i<(banco_usuarios->total_usuarios); i++){
            printf("\nID do Usuario: %d\n", (banco_usuarios->usuario+i)->ID);
            printf("Nome do Usuario: %s\n", (banco_usuarios->usuario+i)->nome);
            printf("CPF do Usuario: %s\n", (banco_usuarios->usuario+i)->cpf);
            printf("Telefone do Usuario: %s\n", (banco_usuarios->usuario+i)->telefone);

            if((banco_usuarios->usuario+i)->isAdmin == 0){
                printf("Tipo de Usuario: Cliente\n");
            }
            else{
                printf("Tipo de Usuario: Gerente\n");
            }
        }
            
    }

    else{
        printf("\nNao ha usuarios em nosso banco de dados. Retornando...\n");
    }

    return;
}