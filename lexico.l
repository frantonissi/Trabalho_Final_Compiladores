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
static char atomo[TAM_NOME];
static void yyerror(const char *);
%}

identificador [a-zA-Z]([a-zA-Z]|[0-9])*
numero        [0-9]+
espaco        [ \t\r]+
novalinha     [\n]
abre_opcional [(]?

%%
    /* Palavras reservadas têm prioridade mesmo antes de um parêntese. */
programa/{abre_opcional}    { return T_PROG; }
inicio/{abre_opcional}      { return T_INICIO; }
fimprograma/{abre_opcional} { return T_FIM; }
leia/{abre_opcional}        { return T_LEIA; }
escreva/{abre_opcional}     { return T_ESCREVA; }
se/{abre_opcional}          { return T_SE; }
entao/{abre_opcional}       { return T_ENTAO; }
senao/{abre_opcional}       { return T_SENAO; }
fimse/{abre_opcional}       { return T_FIMSE; }
enquanto/{abre_opcional}    { return T_ENQTO; }
faca/{abre_opcional}        { return T_FACA; }
fimenquanto/{abre_opcional} { return T_FIMENQTO; }

inteiro/{abre_opcional}     { return T_INTEIRO; }
logico/{abre_opcional}      { return T_LOGICO; }
fn/{abre_opcional}          { return T_FUNCAO; }
fimfn/{abre_opcional}       { return T_FIMFUNCAO; }
retorne/{abre_opcional}     { return T_RETORNE; }

V/{abre_opcional}           { return T_V; }
F/{abre_opcional}           { return T_F; }
E/{abre_opcional}           { return T_E; }
OU/{abre_opcional}          { return T_OU; }
NAO/{abre_opcional}         { return T_NAO; }

"+"                 { return T_MAIS; }
"-"                 { return T_MENOS; }
"*"                 { return T_VEZES; }
div/{abre_opcional}         { return T_DIV; }
">"                 { return T_MAIOR; }
"<"                 { return T_MENOR; }
"="                 { return T_IGUAL; }
"<-"                { return T_ATRIB; }
"("                 { return T_ABRE; }
")"                 { return T_FECHA; }

    /* A barra olha o parêntese sem consumi-lo. */
{identificador}/"(" {
                       if (yyleng >= TAM_NOME)
                           yyerror("Identificador excede 29 caracteres");
                       strcpy(atomo, yytext);
                       return T_NOME_FUNCAO;
                   }
{identificador}    {
                       if (yyleng >= TAM_NOME)
                           yyerror("Identificador excede 29 caracteres");
                       strcpy(atomo, yytext);
                       return T_IDENTIF;
                   }
{numero}           {
                       errno = 0;
                       long valor = strtol(yytext, NULL, 10);
                       if (errno == ERANGE || valor > INT_MAX)
                           yyerror("Constante inteira fora do intervalo");
                       snprintf(atomo, sizeof atomo, "%ld", valor);
                       return T_NUMERO;
                   }
{espaco}           { }
{novalinha}        { nlinha++; }
.                  {
                       char msg[100];
                       snprintf(msg, sizeof msg, "Símbolo '%s' desconhecido", yytext);
                       yyerror(msg);
                   }
%%

int yywrap(void)
{
    return 1;
}
