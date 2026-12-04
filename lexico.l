%{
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
#include <errno.h>
#include <limits.h>
#include "sintatico.h"

static int nlinha = 1;
static void erro_na_linha(int linha, const char *mensagem);
static void yyerror(const char *);

#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = nlinha;

static int palavra_reservada(const char *nome)
{
    static const struct {
        const char *nome;
        int token;
    } palavras[] = {
        {"programa", T_PROG}, {"inicio", T_INICIO}, {"fimprograma", T_FIM},
        {"leia", T_LEIA}, {"escreva", T_ESCREVA},
        {"se", T_SE}, {"entao", T_ENTAO}, {"senao", T_SENAO}, {"fimse", T_FIMSE},
        {"enquanto", T_ENQTO}, {"faca", T_FACA}, {"fimenquanto", T_FIMENQTO},
        {"inteiro", T_INTEIRO}, {"logico", T_LOGICO}, {"div", T_DIV},
        {"V", T_V}, {"F", T_F}, {"E", T_E}, {"OU", T_OU}, {"NAO", T_NAO},
        {"fn", T_FUNCAO}, {"fimfn", T_FIMFUNCAO}, {"retorne", T_RETORNE}
    };

    for (size_t i = 0; i < sizeof palavras / sizeof palavras[0]; i++)
        if (strcmp(nome, palavras[i].nome) == 0)
            return palavras[i].token;
    return 0;
}
%}

%option noyywrap noinput nounput nodefault

identificador [a-zA-Z][a-zA-Z0-9]*
numero        [0-9]+

%%
"+"               { return T_MAIS; }
"-"               { return T_MENOS; }
"*"               { return T_VEZES; }
">"               { return T_MAIOR; }
"<"               { return T_MENOR; }
"="               { return T_IGUAL; }
"<-"              { return T_ATRIB; }
"("               { return T_ABRE; }
")"               { return T_FECHA; }

{identificador}"("? {
    int seguido_de_abre = yytext[yyleng - 1] == '(';
    if (seguido_de_abre)
        yyless(yyleng - 1);

    int token = palavra_reservada(yytext);
    if (token)
        return token;
    if (yyleng >= TAM_NOME)
        yyerror("Identificador excede 29 caracteres");

    memcpy(yylval.nome, yytext, (size_t)yyleng + 1);
    return seguido_de_abre ? T_NOME_FUNCAO : T_IDENTIF;
}

{numero} {
    errno = 0;
    long valor = strtol(yytext, NULL, 10);
    if (errno == ERANGE || valor > INT_MAX)
        yyerror("Constante inteira fora do intervalo");
    yylval.numero = (int)valor;
    return T_NUMERO;
}

[ \t\r]+          { }
\n                { nlinha++; }
.                 {
    char mensagem[100];
    snprintf(mensagem, sizeof mensagem, "Símbolo '%s' desconhecido", yytext);
    yyerror(mensagem);
}
%%
