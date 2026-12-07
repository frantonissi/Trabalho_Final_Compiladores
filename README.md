# Compilador da Linguagem Simples — Funções com Retorno

Projeto acadêmico da disciplina de **Teoria de Linguagens e Compiladores**, do curso de Ciência da Computação da **Universidade Federal de Alfenas (UNIFAL-MG)**.

## Objetivo

Estender o compilador da linguagem **Simples** para permitir a declaração e a chamada de **funções com retorno**, no estilo da linguagem C. O principal diferencial é o comando `retorne`, que pode encerrar uma função em diferentes pontos de seu corpo.

## Funcionalidades

- Reconhecer as palavras reservadas `fn`, `fimfn` e `retorne`.
- Permitir a declaração de funções com tipo de retorno e parâmetros.
- Aceitar o comando `retorne expressao` apenas dentro de funções.
- Permitir múltiplos pontos de retorno em uma mesma função.
- Passar parâmetros **por valor**.
- Verificar a quantidade e os tipos dos argumentos nas chamadas.
- Verificar a compatibilidade entre o valor retornado e o tipo da função.
- Permitir chamadas de funções em expressões, incluindo chamadas aninhadas e recursivas.
- Gerar o código correspondente às chamadas e aos retornos de funções.

**Observação sobre a sintaxe:** o nome da função deve ser seguido imediatamente por `(`, sem espaço. Os parâmetros são escritos sem vírgulas, conforme a sintaxe da linguagem Simples.

## Exemplo de código na linguagem Simples

```text
programa exemplo
fn inteiro maior(inteiro a inteiro b)
inicio
    se a > b
        entao retorne a
        senao retorne b
    fimse
fimfn
inicio
    escreva maior(10 20)
fimprograma
```

No exemplo, a função `maior` recebe dois valores inteiros e devolve o maior deles.

## Implementação

A extensão parte da estrutura da Parte 3 do compilador usado em aula. O léxico guarda o texto de identificadores e números em `atomo`. O sintático usa `empilha` e `desempilha` para guardar tipos, posições na tabela de símbolos e rótulos, e chama `testaTipo` nas operações binárias. A mesma pilha registra os argumentos de cada chamada e o fluxo dos comandos de retorno.

## Tecnologias utilizadas

- **C** — implementação do compilador e suas rotinas auxiliares.
- **Flex** — análise léxica (`lexico.l`).
- **Bison** — análise sintática (`sintatico.y`).
- **GCC** — compilação do código C gerado.
- **Make** — automatização da compilação.

## Estrutura do projeto

```text
.
├── lexico.l       # Regras de análise léxica
├── sintatico.y    # Gramática e ações do compilador
├── utils.c        # Rotinas e estruturas auxiliares
├── makefile       # Compilação do projeto
└── README.md      # Documentação
```

## Compilação e execução

É necessário ter **Flex**, **Bison**, **GCC** e **Make** instalados.

Para compilar:

```bash
make
```

Para executar o compilador com um programa de entrada:

```bash
./simples nomeprograma.simples
```

O compilador também aceita `./simples nomeprograma` e gera `nomeprograma.mvs`. Execute a tradução na Máquina Virtual Simples.

Para remover os arquivos gerados, usando o alvo previsto no `makefile`:

```bash
make limpa
```

## Casos de teste

As quatro traduções do enunciado foram reproduzidas e executadas na Máquina Virtual Simples.

1. **Retorno condicional:** `maior(10 20)`.
2. **Parâmetros e variável local:** `maior(x y)`.
3. **Chamadas aninhadas:** `quadrado(quadrado(x))`.
4. **Recursividade:** `fatorial(x)`.

## Entrega e estudo

- [Trabalho_Final_Compiladores.zip](Trabalho_Final_Compiladores.zip) contém os quatro arquivos solicitados para entrega.
- [GUIA_DE_ESTUDO.md](GUIA_DE_ESTUDO.md) explica a implementação, os quadros de chamada da MVS e os casos de teste, com perguntas para a prova.

## Contexto acadêmico

- **Instituição:** Universidade Federal de Alfenas (UNIFAL-MG)
- **Curso:** Bacharelado em Ciência da Computação
- **Disciplina:** Teoria de Linguagens e Compiladores
- **Professor:** Luiz Eduardo da Silva
- **Trabalho:** Função com retorno

Projeto desenvolvido para fins educacionais, com base no enunciado fornecido na disciplina.
