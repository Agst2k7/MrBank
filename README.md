# MrBank
# 🏦 Sistema Bancário em C

##  Sobre o projeto

Este projeto consiste no desenvolvimento de um **sistema bancário simples utilizando a linguagem C**, desenvolvido como trabalho acadêmico para a disciplina de **Algoritmos e programação 2**.

O sistema tem como objetivo aplicar conceitos fundamentais de programação, manipulação de dados e organização de código por meio da implementação de um CRUD (*Create, Read, Update, Delete*) para o gerenciamento de contas bancárias.

Além das funcionalidades básicas, o projeto incorpora o algoritmo criptográfico **SHA-256** para gerar hashes das senhas dos usuários, explorando conceitos de segurança da informação e proteção de dados.

##  Objetivos

* Aplicar os conceitos de algoritmos e estruturas de dados estudados na disciplina.
* Implementar operações CRUD para o gerenciamento de contas bancárias.
* Praticar modularização e organização de código em C.
* Explorar o uso de funções, estruturas e manipulação de dados.
* Aplicar funções de hash criptográfico para proteção de senhas.
* Desenvolver um sistema de terminal com funcionalidades bancárias básicas.

##  Funcionalidades

### Gerenciamento de contas

* **Create:** cadastro de novas contas bancárias.
* **Read:** consulta e visualização dos dados das contas.
* **Update:** atualização de informações cadastradas.
* **Delete:** remoção de contas existentes.

### Segurança

* Geração de hashes SHA-256 para as senhas dos usuários.
* Comparação de hashes para validação de senhas, conforme a implementação.
* Separação dos módulos de gerenciamento bancário e processamento criptográfico.

### Operações bancárias

* Consulta de saldo.
* Depósitos.
* Saques.
* Gerenciamento de informações das contas.

*As funcionalidades efetivamente disponíveis dependem da versão implementada pelo grupo.*

## 🛠️ Tecnologias utilizadas

* **Linguagem:** C
* **Criptografia:** SHA-256
* **Ambiente de execução:** terminal
* **Controle de versão:** Git e GitHub

##  Compilação e execução

### Pré-requisitos

* Compilador C, como GCC ou Clang.
* Terminal compatível com a execução de programas compilados em C.

### Compilação

```bash
gcc main.c account/account.c encrypt/encryption.c encrypt/HASH.c -o sistema-bancario
```

### Execução

No Linux:

```bash
./MrBank
```

No Windows, utilizando um executável compilado:

```bash
MrBank.exe
```

##  Sobre o SHA-256

O SHA-256 (*Secure Hash Algorithm 256-bit*) é uma função de hash criptográfico que transforma uma entrada de tamanho arbitrário em um resumo de 256 bits, normalmente representado por uma sequência hexadecimal de 64 caracteres.

Neste projeto, o SHA-256 é utilizado para gerar representações hash das senhas, evitando a necessidade de armazená-las diretamente em texto puro.

Para aplicações reais, o SHA-256 isoladamente não é recomendado para armazenamento de senhas. Algoritmos específicos, como Argon2id, scrypt ou bcrypt, são mais apropriados, pois permitem tornar a verificação de senhas computacionalmente mais custosa. Também é recomendável utilizar salts individuais para cada senha.

##  Conceitos aplicados

Durante o desenvolvimento, são explorados os seguintes conceitos:

* Algoritmos e lógica de programação.
* Modularização de código.
* Funções e passagem de parâmetros.
* Estruturas de dados em C.
* Manipulação de registros e contas.
* Operações CRUD.
* Funções de hash criptográfico.
* Organização e manutenção de projetos de software.

##  Limitações

Este projeto possui finalidade exclusivamente acadêmica e didática. Ele não deve ser utilizado para armazenar dinheiro real, credenciais sensíveis ou informações bancárias de usuários reais.

O sistema não necessariamente implementa os mecanismos de segurança, auditoria, persistência, autenticação e integridade exigidos em aplicações financeiras de produção.

##  Autores

Projeto desenvolvido em grupo como parte da disciplina de **Algoritmos 2**, no curso de graduação.

* Integrantes: *Augusto Miguel Garcia Peloso / Miguel Ferreria Lourenço / Gabriel Oliveira Rodrigues / Marcos Paulo Emanuel Martins / Arthur Silva Vieira Leal*
* Instituição: *UFU - Universidade Federal de Uberlândia*
* Disciplina: Algoritmos e programação 2
* Professor: Thiago Pirola Ribeiro
* Ano: 2026

---

**Projeto acadêmico — Sistema Bancário desenvolvido em C.**
