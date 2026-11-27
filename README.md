# Sistema de Gerenciamento de Biblioteca

## Sobre o projeto

Este projeto consiste em um sistema de gerenciamento de biblioteca desenvolvido em linguagem C. Ele permite cadastrar livros, consultar informações, listar livros disponíveis e controlar empréstimos e devoluções.

Além das operações de gerenciamento, o programa utiliza manipulação de arquivos para armazenar os registros dos livros e recuperá-los quando for executado novamente.

## Funcionalidades

O sistema apresenta as seguintes opções:

1. **Adicionar novo livro:** cadastra o título, o autor e o ano de publicação. O livro é registrado inicialmente como disponível.
2. **Buscar livro pelo título:** procura um livro pelo título informado e apresenta seus dados e seu status.
3. **Listar livros disponíveis:** exibe os livros que estão disponíveis para empréstimo.
4. **Marcar livro como emprestado:** altera o status do livro para emprestado, caso esteja disponível.
5. **Marcar livro como devolvido:** altera o status do livro para disponível, caso esteja emprestado.
6. **Sair:** encerra a execução do programa.

## Estrutura dos dados

As informações de cada livro são armazenadas em uma estrutura (`struct livro`), com os seguintes campos:

| Campo | Tipo | Descrição |
|---|---|---|
| `titulo` | `char[100]` | Título do livro |
| `autor` | `char[100]` | Autor do livro |
| `ano` | `int` | Ano de publicação |
| `disponivel` | `int` | Status de disponibilidade |

O campo `disponivel` utiliza os valores `1` para indicar que o livro está disponível e `0` para indicar que está emprestado.

Os registros são organizados em um vetor com capacidade máxima de 100 livros.

## Organização das funções

| Função | Responsabilidade |
|---|---|
| `salvar()` | Grava os registros dos livros no arquivo `livros.dat`. |
| `carregar()` | Recupera os registros armazenados no arquivo e atualiza a quantidade de livros. |
| `adicionar()` | Cadastra um novo livro no vetor. |
| `buscar()` | Procura um livro pelo título. |
| `listardisponiveis()` | Lista os livros disponíveis. |
| `emprestarlivro()` | Registra o empréstimo de um livro. |
| `devolverlivro()` | Registra a devolução de um livro. |
| `main()` | Exibe o menu e controla a execução das opções. |

## Manipulação de arquivos

O programa utiliza um arquivo binário chamado `livros.dat` para manter os dados entre diferentes execuções.

As funções de arquivo utilizadas são:

- `fopen()`: abre o arquivo para leitura ou escrita.
- `fread()`: lê os registros armazenados.
- `fwrite()`: grava os registros no arquivo.
- `fclose()`: fecha o arquivo após a operação.

### Carregamento dos dados

No início da execução, a função `carregar()` tenta abrir `livros.dat` no modo `rb` (leitura binária). Se o arquivo não puder ser aberto, a quantidade de livros é inicializada em zero. Caso consiga abri-lo, os registros são lidos para o vetor.

### Salvamento dos dados

A função `salvar()` abre `livros.dat` no modo `wb` (escrita binária) e grava os livros cadastrados. O salvamento é chamado após as operações de cadastro, empréstimo e devolução, e também ao sair do programa.

> **Atenção:** o modo `wb` substitui o conteúdo anterior do arquivo. O programa regrava o conjunto de registros do vetor a cada salvamento.

## Como compilar

É necessário ter um compilador C, como o GCC, instalado.

No terminal, dentro da pasta que contém `main.c`, execute:

```bash
gcc main.c -o biblioteca
```

## Como executar

No Linux:

```bash
./biblioteca
```

No Windows, usando GCC:

```bash
biblioteca.exe
```

O arquivo `livros.dat` será criado no diretório de trabalho do programa quando ocorrer o primeiro salvamento bem-sucedido.

## Conceitos de programação utilizados

- **Structs:** agrupamento dos dados de cada livro.
- **Vetores:** armazenamento de vários registros.
- **Strings:** leitura e comparação dos títulos e autores.
- **Funções:** divisão do programa em tarefas.
- **Ponteiros:** passagem do endereço de `qtd` para que as funções possam atualizar a quantidade de livros.
- **Condicionais:** decisões com `if`, `else` e `switch`.
- **Laços de repetição:** percorrer os livros e manter o menu em execução.
- **Manipulação de arquivos:** leitura e gravação dos registros em arquivo binário.

## Limitações

- O sistema permite armazenar até 100 livros.
- A busca compara o título completo e diferencia letras maiúsculas e minúsculas.
- Os dados são armazenados em um arquivo binário local (`livros.dat`).
- O programa não utiliza banco de dados nem oferece cadastro de usuários ou histórico de empréstimos.

## Objetivo acadêmico

O projeto tem como objetivo praticar conceitos fundamentais da linguagem C por meio da construção de um sistema de gerenciamento de biblioteca, incluindo o uso de estruturas, vetores, funções, ponteiros, strings e manipulação de arquivos.
