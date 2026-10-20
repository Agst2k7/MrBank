# MR Bank

Sistema bancário acadêmico desenvolvido para o trabalho da disciplina **Algoritmos e Programação II**. O objetivo é praticar manipulação de registros, operações CRUD, relacionamento entre estruturas de dados, consultas e geração de relatórios em arquivos de texto.

> **Escopo:** as funcionalidades descritas no documento da primeira entrega formam os requisitos principais. O sistema de login e os recursos relacionados ao hash de senhas são uma extensão planejada pelo grupo.

## Integrantes

- Arthur Silva Vieira Leal
- Augusto Miguel Garcia Peloso
- Gabriel Oliveira Rodrigues
- Marcos Paulo Emanuel Martins
- Miguel Ferreira Lourenço

## Funcionalidades previstas

### Gerenciamento de registros

O programa oferecerá um menu para cadastrar, consultar, alterar e excluir (**CRUD**) os seguintes registros:

- **Clientes:** pessoas titulares das contas.
- **Gerentes:** responsáveis associados às contas.
- **Contas:** registros que relacionam um cliente a um gerente.

Também será possível listar todos os clientes e todos os gerentes cadastrados.

### Consultas de contas

As consultas de contas poderão ser filtradas por:

- **ID do cliente:** exibe todas as contas vinculadas ao cliente informado.
- **ID do gerente:** exibe todas as contas vinculadas ao gerente informado.
- **Tipo de conta:** exibe todas as contas do tipo escolhido.

Cada resultado deverá apresentar todos os campos da conta e, adicionalmente, o nome e o telefone do cliente e do gerente relacionados.

### Relatórios em arquivo de texto

O sistema poderá gerar relatórios `.txt` com base nos mesmos três filtros disponíveis nas consultas: cliente, gerente ou tipo de conta.

Cada relatório incluirá todos os campos das contas encontradas e os dados associados do cliente e do gerente, sem repetir os campos de identificação que já estejam presentes no registro da conta.

## Estruturas de dados

O projeto utiliza três tipos de registro conceituais.

### `Cliente` — estrutura independente

| Campo | Regra |
|---|---|
| ID do cliente | Único, gerado automaticamente por um contador e não alterável pelo usuário. |
| Nome | Nome do cliente. |
| CPF | Deve ser único e pode ser alterado. |
| Telefone | Telefone para contato. |

### `Gerente` — estrutura independente

| Campo | Regra |
|---|---|
| ID do gerente | Único, gerado automaticamente por um contador e não alterável pelo usuário. |
| Nome | Nome do gerente. |
| CPF | Deve ser único e pode ser alterado. |
| Telefone | Telefone para contato. |

### `Conta` — estrutura relacional

| Campo | Regra |
|---|---|
| ID da conta | Único, gerado automaticamente por um contador e não alterável pelo usuário. |
| ID do cliente | Identifica o cliente associado à conta. |
| ID do gerente | Identifica o gerente associado à conta. |
| Tipo de conta | Corrente, poupança ou mista. |
| Saldo | Saldo registrado para a conta. |

A estrutura `Conta` relaciona os registros de `Cliente` e `Gerente` por meio dos respectivos IDs. O uso de IDs únicos também será o critério principal para localizar registros durante consultas e alterações.

## Login e segurança — extensão planejada

Além dos requisitos descritos na proposta, o grupo pretende implementar um sistema de autenticação para explorar conceitos de segurança da informação. A funcionalidade poderá incluir:

- cadastro de credenciais e autenticação por login;
- armazenamento de um **hash da senha**, em vez da senha em texto puro;
- verificação da senha informada durante o login por meio da comparação do hash calculado com o valor armazenado.

### Observação sobre SHA-256

SHA-256 é uma função de **hash criptográfico**, não um método de criptografia reversível. Para fins didáticos, o projeto pretende explorar SHA-256 no tratamento das senhas. Entretanto, **SHA-256 aplicado diretamente à senha não é considerado uma solução adequada para armazenamento de senhas em sistemas reais**, pois é rápido e facilita ataques de tentativa de senhas caso o arquivo de dados seja exposto.

Para um sistema real, deve-se preferir um algoritmo específico para armazenamento de senhas, como **Argon2id**, **scrypt**, **bcrypt** ou **PBKDF2**, com parâmetros apropriados e salt individual por usuário. A implementação acadêmica deverá deixar explícita essa limitação caso mantenha SHA-256 puro.

## Regras gerais

- Os IDs são gerados automaticamente e não podem ser alterados pelo usuário.
- As operações de consulta e alteração são direcionadas pelo ID do registro.
- Os CPFs devem ser únicos e podem ser alterados.
- As contas devem referenciar IDs de cliente e gerente válidos.
- Os relatórios devem incluir as contas correspondentes ao filtro selecionado e os dados associados de cliente e gerente.

## Objetivos acadêmicos

O projeto busca aplicar conceitos de Algoritmos e Programação II, com ênfase em:

- modelagem de registros com estruturas;
- relacionamento entre estruturas por identificadores;
- operações de cadastro, consulta, alteração e exclusão;
- filtragem e listagem de registros;
- geração de relatórios em texto;
- introdução a hash criptográfico e autenticação de usuários.

## Observação sobre o escopo

Este README descreve os requisitos da proposta e as funcionalidades adicionais planejadas. A presença de uma funcionalidade nesta documentação não significa, por si só, que ela já esteja implementada; o status deve ser atualizado conforme o desenvolvimento do projeto.
