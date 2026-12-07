# MrBank

Sistema de gerenciamento bancário desenvolvido em C como projeto acadêmico. O MrBank permite administrar usuários, contas bancárias e movimentações financeiras por meio de uma interface interativa no terminal.

## Integrantes

- Arthur Silva Vieira Leal - 12611BSI226
- Augusto Miguel Garcia Peloso - 12611BSI206
- Gabriel Oliveira Rodrigues - 12611BSI204
- Marcos Paulo Emanuel Martins - 12611BSI261
- Miguel Ferreira Lourenço - 12611BSI239

## Funcionalidades

- **Gerenciamento de usuários:** cadastro, consulta, alteração e exclusão.
- **Gerenciamento de contas:** cadastro, consulta, alteração e exclusão de contas.
- **Movimentações financeiras:** cadastro, consulta, alteração e exclusão de movimentações.
- **Relatórios:** visualização de movimentações no terminal e geração de relatórios em `.txt`.
- **Persistência de dados:** armazenamento das informações em arquivos binários.

## Segurança

O projeto possui mecanismos básicos de segurança:

- **Hash + Salt:** as senhas são armazenadas como hashes SHA-256 associados a salts individuais, evitando o armazenamento de senhas em texto puro.
- **Rate Limit:** implementação de intervalos de espera entre tentativas de autenticação, com duração crescente a cada sequência de tentativas.
- **Autenticação:** acesso ao sistema mediante nome de usuário, ID e senha.

## Login padrão

Na primeira execução, o sistema cria automaticamente um usuário administrador padrão.

| Campo | Credencial |
|---|---|
| Usuário | `admin` |
| ID | `0` |
| Senha | `admin` |

## Tecnologias utilizadas

- Linguagem C
- GCC
- Biblioteca padrão do C
- Biblioteca matemática (`libm`)
- SHA-256 (hash de senhas)

## Compatibilidade

- **Sistema operacional:** Linux
- Windows e macOS não são testados/suportados.

## Compilação

Certifique-se de ter o GCC instalado.

Na raiz do projeto, execute:

```bash
gcc main.c \
./utils/CLI/CLI.c \
./utils/CLI/menus.c \
./utils/utilidades/utilidades.c \
./utils/structs/usuario.c \
./utils/structs/conta.c \
./utils/structs/movimentacao.c \
./utils/encrypt/encryption.c \
./utils/encrypt/sha256.c \
./utils/authentification/auth.c \
-lm \
-o ./builds/MrBank
```

## Execução

Execute o programa a partir da pasta raiz do projeto:

```bash
./builds/MrBank
```

Na primeira execução, caso os arquivos de armazenamento não existam, o programa solicitará sua criação.

Os dados são armazenados no diretório `data/`:

```text
data/
├── banco_usuarios.bin
├── banco_contas.bin
└── banco_movimentacoes.bin
```

**Atenção:** não exclua esses arquivos se desejar preservar os dados cadastrados.

## Estrutura do projeto

```text
MrBank/
├── builds/
├── data/
├── main.c
├── compile.txt
├── README.md
└── utils/
    ├── authentification/
    ├── CLI/
    ├── encrypt/
    ├── structs/
    └── utilidades/
```

## Observação

Este projeto foi desenvolvido para fins acadêmicos e educacionais. Seus mecanismos de segurança são implementações didáticas e não devem ser considerados suficientes para proteger um sistema bancário real.

