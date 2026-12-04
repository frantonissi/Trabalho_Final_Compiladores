/*+---------------------------------------------------------------------
 | UNIFAL - Universidade Federal de Alfenas.
 | BACHARELADO EM CIENCIA DA COMPUTACAO.
 | Trabalho ..: Funcao com retorno
 | Disciplina : Teoria de Linguagens e Compiladores
 | Professor .: Luiz Eduardo da Silva
 | Aluno .....: Francisco Tóro Tonissi ra: 2025.1.08.025
 | Aluno .....: Guilherme de Oliveira Aredes ra: 2025.1.08.026
 | Data ......: 03/12/2026
 +---------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include "sintatico.h"

static void erro_na_linha(int linha, const char *mensagem);

enum { TAMTAB = 100 };

typedef enum {
    VAR_GLOBAL,
    VAR_LOCAL,
    PARAMETRO,
    FUNCAO
} Categoria;

typedef struct {
    char nome[TAM_NOME];
    Tipo tipo;
    Categoria categoria;
    int endereco;
    int quantidade_parametros;
    Tipo tipos_parametros[TAMTAB];
} Simbolo;

static Simbolo tabsimb[TAMTAB];
static int total_simbolos;
static int inicio_escopo;

static void erro_identificador(int linha, const char *mensagem, const char *nome)
{
    char erro[150];
    snprintf(erro, sizeof erro, "%s: '%s'", mensagem, nome);
    erro_na_linha(linha, erro);
}

static int insere_simbolo(const char *nome, Tipo tipo, Categoria categoria, int endereco,
                          int linha)
{
    for (int i = inicio_escopo; i < total_simbolos; i++)
        if (strcmp(nome, tabsimb[i].nome) == 0)
            erro_identificador(linha, "Identificador duplicado no mesmo escopo", nome);
    if (total_simbolos >= TAMTAB)
        erro_na_linha(linha, "Tabela de símbolos cheia");

    int posicao = total_simbolos++;
    tabsimb[posicao] = (Simbolo){ .tipo = tipo, .categoria = categoria, .endereco = endereco };
    strcpy(tabsimb[posicao].nome, nome);
    return posicao;
}

static int busca_simbolo(const char *nome, int linha)
{
    for (int i = total_simbolos - 1; i >= 0; i--)
        if (strcmp(nome, tabsimb[i].nome) == 0)
            return i;

    erro_identificador(linha, "Identificador não encontrado", nome);
    return -1;
}

static int busca_variavel(const char *nome, int linha)
{
    int posicao = busca_simbolo(nome, linha);
    if (tabsimb[posicao].categoria == FUNCAO)
        erro_identificador(linha, "Função usada como variável", nome);
    return posicao;
}

static int busca_funcao(const char *nome, int linha)
{
    int posicao = busca_simbolo(nome, linha);
    if (tabsimb[posicao].categoria != FUNCAO)
        erro_identificador(linha, "Identificador não é uma função", nome);
    return posicao;
}

static void gera_acesso(FILE *saida, int posicao, const char *global, const char *local)
{
    const Simbolo *simbolo = &tabsimb[posicao];
    const char *instrucao = simbolo->categoria == VAR_GLOBAL ? global : local;
    fprintf(saida, "\t%s\t%d\n", instrucao, simbolo->endereco);
}

static void gera_constante(FILE *saida, int valor)
{
    if (valor <= 99999) {
        fprintf(saida, "\tCRCT\t%d\n", valor);
        return;
    }

    /* O leitor da MVS aceita operandos de até cinco dígitos. */
    const int base = 10000;
    gera_constante(saida, valor / base);
    fprintf(saida, "\tCRCT\t%d\n\tMULT\n\tCRCT\t%d\n\tSOMA\n", base, valor % base);
}

static Tipo gera_operacao(FILE *saida, Tipo esquerda, Tipo direita, Tipo operandos,
                          Tipo resultado, const char *instrucao, int linha)
{
    if (esquerda != operandos || direita != operandos)
        erro_na_linha(linha, "Incompatibilidade de tipos na expressão");
    fprintf(saida, "\t%s\n", instrucao);
    return resultado;
}

static void confere_argumento(Chamada *chamada, Tipo tipo, int linha)
{
    const Simbolo *funcao = &tabsimb[chamada->funcao];
    int indice = chamada->quantidade;
    if (indice >= funcao->quantidade_parametros)
        erro_identificador(linha, "Argumentos em excesso na chamada da função", funcao->nome);
    if (tipo != funcao->tipos_parametros[indice]) {
        char erro[150];
        snprintf(erro, sizeof erro, "Tipo incompatível no argumento %d da função '%s'",
                 indice + 1, funcao->nome);
        erro_na_linha(linha, erro);
    }
    chamada->quantidade++;
}
