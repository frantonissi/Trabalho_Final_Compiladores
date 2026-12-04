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
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "sintatico.h"
#include "lexico.c"
#include "utils.c"

static int total_globais;
static int total_locais;
static int rotulo;
static int funcao_atual = -1;
static char *nome_temporario;

static void declara_variavel(const char *nome, Tipo tipo, int linha)
{
    if (funcao_atual < 0)
        insere_simbolo(nome, tipo, VAR_GLOBAL, total_globais++, linha);
    else
        insere_simbolo(nome, tipo, VAR_LOCAL, total_locais++, linha);
}
%}

%code requires {
    enum { TAM_NOME = 30 };

    typedef enum { INT, LOG } Tipo;

    typedef struct {
        int funcao;
        int quantidade;
    } Chamada;
}

%union {
    char nome[TAM_NOME];
    int numero;
    Tipo tipo;
    Chamada chamada;
}

%token T_PROG "programa"
%token T_INICIO "inicio"
%token T_FIM "fimprograma"
%token <nome> T_IDENTIF "identificador"
%token <nome> T_NOME_FUNCAO "nome de função seguido de '(' sem espaço"
%token T_LEIA "leia"
%token T_ESCREVA "escreva"
%token T_ENQTO "enquanto"
%token T_FACA "faca"
%token T_FIMENQTO "fimenquanto"
%token T_SE "se"
%token T_ENTAO "entao"
%token T_SENAO "senao"
%token T_FIMSE "fimse"
%token T_ATRIB "<-"
%token T_VEZES "*"
%token T_DIV "div"
%token T_MAIS "+"
%token T_MENOS "-"
%token T_MAIOR ">"
%token T_MENOR "<"
%token T_IGUAL "="
%token T_E "E"
%token T_OU "OU"
%token T_V "V"
%token T_F "F"
%token <numero> T_NUMERO "número"
%token T_NAO "NAO"
%token T_ABRE "("
%token T_FECHA ")"
%token T_LOGICO "logico"
%token T_INTEIRO "inteiro"
%token T_FUNCAO "fn"
%token T_FIMFUNCAO "fimfn"
%token T_RETORNE "retorne"
%token YYEOF 0 "fim do arquivo"

%type <tipo> tipo lista_variaveis expressao termo chamada
%type <numero> lista_comandos comando selecao
%type <chamada> argumentos

%define parse.error custom
%define parse.lac full
%locations

%left T_E T_OU
%left T_IGUAL
%left T_MAIOR T_MENOR
%left T_MAIS T_MENOS
%left T_VEZES T_DIV

%%
programa
    : T_PROG T_IDENTIF
        { fprintf(yyout, "\tINPP\n"); }
      variaveis
        {
            if (total_globais)
                fprintf(yyout, "\tAMEM\t%d\n", total_globais);
        }
      funcoes T_INICIO
        {
            if (rotulo)
                fprintf(yyout, "L0\tNADA\n");
        }
      lista_comandos T_FIM
        {
            if (total_globais)
                fprintf(yyout, "\tDMEM\t%d\n", total_globais);
            fprintf(yyout, "\tFIMP\n");
        }
    ;

variaveis
    : %empty
    | variaveis lista_variaveis
    ;

lista_variaveis
    : tipo T_IDENTIF                     { declara_variavel($2, $1, @2.first_line); $$ = $1; }
    | lista_variaveis T_IDENTIF          { declara_variavel($2, $1, @2.first_line); $$ = $1; }
    ;

tipo
    : T_LOGICO                           { $$ = LOG; }
    | T_INTEIRO                          { $$ = INT; }
    ;

funcoes
    : %empty
    | funcoes funcao
    ;

funcao
    : cabecalho_funcao variaveis T_INICIO
        {
            fprintf(yyout, "L%d\tENSP\n", tabsimb[funcao_atual].endereco);
            if (total_locais)
                fprintf(yyout, "\tAMEM\t%d\n", total_locais);
        }
      lista_comandos T_FIMFUNCAO
        {
            if (!$5)
                erro_identificador(@6.first_line, "Função pode chegar a fimfn sem executar retorne",
                                   tabsimb[funcao_atual].nome);
            total_simbolos = inicio_escopo;
            inicio_escopo = 0;
            funcao_atual = -1;
        }
    ;

cabecalho_funcao
    : T_FUNCAO tipo T_NOME_FUNCAO
        {
            if (!rotulo)
                fprintf(yyout, "\tDSVS\tL0\n");
            funcao_atual = insere_simbolo($3, $2, FUNCAO, ++rotulo, @3.first_line);
            inicio_escopo = total_simbolos;
            total_locais = 0;
        }
      T_ABRE parametros T_FECHA
        {
            int quantidade = tabsimb[funcao_atual].quantidade_parametros;
            for (int i = 0; i < quantidade; i++)
                tabsimb[inicio_escopo + i].endereco = i - quantidade - 2;
        }
    ;

parametros
    : %empty
    | parametros tipo T_IDENTIF
        {
            insere_simbolo($3, $2, PARAMETRO, 0, @3.first_line);
            Simbolo *funcao = &tabsimb[funcao_atual];
            funcao->tipos_parametros[funcao->quantidade_parametros++] = $2;
        }
    ;

lista_comandos
    : %empty                             { $$ = 0; }
    | lista_comandos comando             { $$ = $1 || $2; }
    ;

comando
    : leitura                            { $$ = 0; }
    | escrita                            { $$ = 0; }
    | repeticao                          { $$ = 0; }
    | selecao                            { $$ = $1; }
    | atribuicao                         { $$ = 0; }
    | retorno                            { $$ = 1; }
    ;

leitura
    : T_LEIA T_IDENTIF
        {
            int posicao = busca_variavel($2, @2.first_line);
            fprintf(yyout, "\tLEIA\n");
            gera_acesso(yyout, posicao, "ARZG", "ARZL");
        }
    ;

escrita
    : T_ESCREVA expressao                { fprintf(yyout, "\tESCR\n"); }
    ;

repeticao
    : T_ENQTO
        <numero>{
            $$ = ++rotulo;
            fprintf(yyout, "L%d\tNADA\n", $$);
        }[inicio_laco]
      expressao T_FACA
        <numero>{
            if ($3 != LOG)
                erro_na_linha(@3.first_line, "Incompatibilidade de tipo na repetição");
            $$ = ++rotulo;
            fprintf(yyout, "\tDSVF\tL%d\n", $$);
        }[fim_laco]
      lista_comandos T_FIMENQTO
        {
            fprintf(yyout, "\tDSVS\tL%d\n", $inicio_laco);
            fprintf(yyout, "L%d\tNADA\n", $fim_laco);
        }
    ;

selecao
    : T_SE expressao T_ENTAO
        <numero>{
            if ($2 != LOG)
                erro_na_linha(@2.first_line, "Incompatibilidade de tipo na seleção");
            $$ = ++rotulo;
            fprintf(yyout, "\tDSVF\tL%d\n", $$);
        }[rotulo_senao]
      lista_comandos[ramo_entao] T_SENAO
        <numero>{
            $$ = ++rotulo;
            fprintf(yyout, "\tDSVS\tL%d\n", $$);
            fprintf(yyout, "L%d\tNADA\n", $rotulo_senao);
        }[fim_selecao]
      lista_comandos[ramo_senao] T_FIMSE
        {
            fprintf(yyout, "L%d\tNADA\n", $fim_selecao);
            $$ = $ramo_entao && $ramo_senao;
        }
    ;

atribuicao
    : T_IDENTIF T_ATRIB expressao
        {
            int posicao = busca_variavel($1, @1.first_line);
            if ($3 != tabsimb[posicao].tipo)
                erro_na_linha(@2.first_line, "Incompatibilidade de tipos na atribuição");
            gera_acesso(yyout, posicao, "ARZG", "ARZL");
        }
    ;

retorno
    : T_RETORNE
        {
            if (funcao_atual < 0)
                erro_na_linha(@1.first_line, "retorne só pode ser usado dentro de função");
        }
      expressao
        {
            const Simbolo *funcao = &tabsimb[funcao_atual];
            int quantidade = funcao->quantidade_parametros;
            if ($3 != funcao->tipo)
                erro_identificador(@1.first_line, "Tipo incompatível no retorno da função",
                                   funcao->nome);
            fprintf(yyout, "\tARZL\t%d\n", -quantidade - 3);
            if (total_locais)
                fprintf(yyout, "\tDMEM\t%d\n", total_locais);
            fprintf(yyout, "\tRTSP\t%d\n", quantidade);
        }
    ;

expressao
    : expressao T_VEZES expressao        { $$ = gera_operacao(yyout, $1, $3, INT, INT, "MULT", @2.first_line); }
    | expressao T_DIV expressao          { $$ = gera_operacao(yyout, $1, $3, INT, INT, "DIVI", @2.first_line); }
    | expressao T_MAIS expressao         { $$ = gera_operacao(yyout, $1, $3, INT, INT, "SOMA", @2.first_line); }
    | expressao T_MENOS expressao        { $$ = gera_operacao(yyout, $1, $3, INT, INT, "SUBT", @2.first_line); }
    | expressao T_MAIOR expressao        { $$ = gera_operacao(yyout, $1, $3, INT, LOG, "CMMA", @2.first_line); }
    | expressao T_MENOR expressao        { $$ = gera_operacao(yyout, $1, $3, INT, LOG, "CMME", @2.first_line); }
    | expressao T_IGUAL expressao        { $$ = gera_operacao(yyout, $1, $3, INT, LOG, "CMIG", @2.first_line); }
    | expressao T_E expressao            { $$ = gera_operacao(yyout, $1, $3, LOG, LOG, "CONJ", @2.first_line); }
    | expressao T_OU expressao           { $$ = gera_operacao(yyout, $1, $3, LOG, LOG, "DISJ", @2.first_line); }
    | termo                             { $$ = $1; }
    ;

termo
    : T_IDENTIF
        {
            int posicao = busca_variavel($1, @1.first_line);
            gera_acesso(yyout, posicao, "CRVG", "CRVL");
            $$ = tabsimb[posicao].tipo;
        }
    | T_NUMERO
        {
            gera_constante(yyout, $1);
            $$ = INT;
        }
    | T_V
        {
            fprintf(yyout, "\tCRCT\t1\n");
            $$ = LOG;
        }
    | T_F
        {
            fprintf(yyout, "\tCRCT\t0\n");
            $$ = LOG;
        }
    | T_NAO termo
        {
            if ($2 != LOG)
                erro_na_linha(@1.first_line, "O operando de NAO precisa ser logico");
            fprintf(yyout, "\tNEGA\n");
            $$ = LOG;
        }
    | T_ABRE expressao T_FECHA           { $$ = $2; }
    | chamada                            { $$ = $1; }
    ;

chamada
    : argumentos T_FECHA
        {
            const Simbolo *funcao = &tabsimb[$1.funcao];
            if ($1.quantidade != funcao->quantidade_parametros)
                erro_identificador(@2.first_line, "Argumentos insuficientes na chamada da função",
                                   funcao->nome);
            fprintf(yyout, "\tSVCP\n\tDSVS\tL%d\n", funcao->endereco);
            $$ = funcao->tipo;
        }
    ;

argumentos
    : T_NOME_FUNCAO T_ABRE
        {
            $$ = (Chamada){ .funcao = busca_funcao($1, @1.first_line), .quantidade = 0 };
            fprintf(yyout, "\tAMEM\t1\n");
        }
    | argumentos expressao
        {
            $$ = $1;
            confere_argumento(&$$, $2, @2.first_line);
        }
    ;
%%

static void erro_na_linha(int linha, const char *mensagem)
{
    fprintf(stderr, "Erro na linha %d.\n  %s\n", linha, mensagem);
    exit(10);
}

static void yyerror(const char *mensagem)
{
    erro_na_linha(nlinha, mensagem);
}

static int yyreport_syntax_error(const yypcontext_t *contexto)
{
    yysymbol_kind_t esperados[YYNTOKENS];
    int quantidade = yypcontext_expected_tokens(contexto, esperados, YYNTOKENS);
    if (quantidade < 0)
        return quantidade;

    yysymbol_kind_t encontrado = yypcontext_token(contexto);
    int linha = encontrado == YYSYMBOL_YYEOF ? nlinha : yypcontext_location(contexto)->first_line;
    fprintf(stderr, "Erro de sintaxe na linha %d.\n  Símbolo encontrado: %s\n",
            linha, yysymbol_name(encontrado));
    if (quantidade) {
        fprintf(stderr, "  Símbolos esperados: %s", yysymbol_name(esperados[0]));
        for (int i = 1; i < quantidade; i++)
            fprintf(stderr, ", %s", yysymbol_name(esperados[i]));
        fputc('\n', stderr);
    }
    return 0;
}

static void libera_temporario(void)
{
    if (!nome_temporario)
        return;
    remove(nome_temporario);
    free(nome_temporario);
    nome_temporario = NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Uso: %s nomeprograma[.simples]\n", argv[0]);
        return 20;
    }

    size_t base = strlen(argv[1]);
    const char extensao[] = ".simples";
    size_t tamanho_extensao = sizeof extensao - 1;
    if (base >= tamanho_extensao &&
        strcmp(argv[1] + base - tamanho_extensao, extensao) == 0)
        base -= tamanho_extensao;

    char entrada[base + sizeof extensao];
    char saida[base + sizeof ".mvs"];
    memcpy(entrada, argv[1], base);
    memcpy(entrada + base, extensao, sizeof extensao);
    memcpy(saida, argv[1], base);
    memcpy(saida + base, ".mvs", sizeof ".mvs");

    yyin = fopen(entrada, "r");
    if (!yyin) {
        perror(entrada);
        return 20;
    }

    struct stat info_entrada;
    if (fstat(fileno(yyin), &info_entrada) != 0) {
        perror(entrada);
        fclose(yyin);
        return 20;
    }
    if (S_ISDIR(info_entrada.st_mode)) {
        fprintf(stderr, "%s é um diretório\n", entrada);
        fclose(yyin);
        return 20;
    }

    size_t tamanho_temporario = base + sizeof ".mvs.XXXXXX";
    nome_temporario = malloc(tamanho_temporario);
    if (!nome_temporario) {
        perror("Nome do arquivo temporário");
        fclose(yyin);
        return 20;
    }
    snprintf(nome_temporario, tamanho_temporario, "%s.XXXXXX", saida);
    int descritor = mkstemp(nome_temporario);
    if (descritor < 0) {
        perror(nome_temporario);
        free(nome_temporario);
        fclose(yyin);
        return 20;
    }
    atexit(libera_temporario);
    yyout = fdopen(descritor, "w");
    if (!yyout) {
        perror(nome_temporario);
        close(descritor);
        fclose(yyin);
        return 20;
    }

    int resultado = yyparse();
    fclose(yyin);
    int erro_escrita = ferror(yyout);
    if (fclose(yyout) == EOF)
        erro_escrita = 1;

    int status = 0;
    if (resultado) {
        status = 10;
    } else if (erro_escrita) {
        fprintf(stderr, "Erro ao gravar %s\n", saida);
        status = 20;
    } else if (rename(nome_temporario, saida) != 0) {
        perror(saida);
        status = 20;
    } else {
        free(nome_temporario);
        nome_temporario = NULL;
    }

    return status;
}
