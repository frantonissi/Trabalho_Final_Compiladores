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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.c"
#include "lexico.c"

static int contavar;
static int rotulo;
static int tipo_declarado;
static int funcao_atual = -1;
%}

%token T_PROG T_INICIO T_FIM T_IDENTIF T_NOME_FUNCAO T_NUMERO
%token T_LEIA T_ESCREVA
%token T_ENQTO T_FACA T_FIMENQTO T_SE T_ENTAO T_SENAO T_FIMSE
%token T_ATRIB T_VEZES T_DIV T_MAIS T_MENOS T_MAIOR T_MENOR T_IGUAL
%token T_E T_OU T_V T_F T_NAO T_ABRE T_FECHA
%token T_LOGICO T_INTEIRO T_FUNCAO T_FIMFUNCAO T_RETORNE

%define parse.error custom

%left T_E T_OU
%left T_IGUAL
%left T_MAIOR T_MENOR
%left T_MAIS T_MENOS
%left T_VEZES T_DIV

%%
programa
    : cabecalho
        { fprintf(yyout, "\tINPP\n"); }
      variaveis
        {
            empilha(contavar, 'c');
            if (contavar > 0)
                fprintf(yyout, "\tAMEM\t%d\n", contavar);
        }
      funcoes T_INICIO
        {
            if (rotulo > 0)
                fprintf(yyout, "L0\tNADA\n");
        }
      bloco_comandos T_FIM
        {
            desempilha('v');
            int conta = desempilha('c');
            if (conta > 0)
                fprintf(yyout, "\tDMEM\t%d\n", conta);
            fprintf(yyout, "\tFIMP\n");
        }
    ;

cabecalho
    : T_PROG T_IDENTIF
    ;

variaveis
    : /* vazio */
    | tipo lista_variaveis variaveis
    ;

tipo
    : T_LOGICO  { tipo_declarado = LOG; }
    | T_INTEIRO { tipo_declarado = INT; }
    ;

lista_variaveis
    : variavel
    | lista_variaveis variavel
    ;

variavel
    : T_IDENTIF
        {
            Categoria categoria = funcao_atual < 0 ? VAR_GLOBAL : VAR_LOCAL;
            inseresimbolo(atomo, tipo_declarado, categoria, contavar++);
        }
    ;

funcoes
    : /* vazio */
    | funcoes funcao
    ;

funcao
    : cabecalho_funcao variaveis T_INICIO
        {
            fprintf(yyout, "L%d\tENSP\n", tabsimb[funcao_atual].end);
            if (contavar > 0)
                fprintf(yyout, "\tAMEM\t%d\n", contavar);
        }
      bloco_comandos T_FIMFUNCAO
        {
            if (!desempilha('v'))
                erro_identificador("Função pode chegar a fimfn sem executar retorne",
                                   tabsimb[funcao_atual].nome);
            topotab = inicio_escopo;
            inicio_escopo = 0;
            funcao_atual = -1;
        }
    ;

cabecalho_funcao
    : T_FUNCAO tipo T_NOME_FUNCAO
        {
            if (rotulo == 0)
                fprintf(yyout, "\tDSVS\tL0\n");
            funcao_atual = inseresimbolo(atomo, tipo_declarado, FUNCAO, ++rotulo);
            inicio_escopo = topotab;
            contavar = 0;
        }
      T_ABRE parametros T_FECHA
        {
            int quantidade = tabsimb[funcao_atual].quantidade_parametros;
            for (int i = 0; i < quantidade; i++)
                tabsimb[inicio_escopo + i].end = i - quantidade - 2;
        }
    ;

parametros
    : /* vazio */
    | parametros tipo T_IDENTIF
        {
            inseresimbolo(atomo, tipo_declarado, PARAMETRO, 0);
            tiptab *funcao = &tabsimb[funcao_atual];
            funcao->tipos_parametros[funcao->quantidade_parametros++] = tipo_declarado;
        }
    ;

/* Cada bloco guarda se todos os caminhos chegam a retorne. */
bloco_comandos
    : { empilha(0, 'v'); } lista_comandos
    ;

lista_comandos
    : /* vazio */
    | comando lista_comandos
    ;

comando
    : leitura
    | escrita
    | repeticao
    | selecao
    | atribuicao
    | retorno
    ;

leitura
    : T_LEIA T_IDENTIF
        {
            int pos = busca_variavel(atomo);
            fprintf(yyout, "\tLEIA\n");
            gera_acesso(yyout, pos, "ARZG", "ARZL");
        }
    ;

escrita
    : T_ESCREVA expressao
        {
            desempilha('t');
            fprintf(yyout, "\tESCR\n");
        }
    ;

repeticao
    : T_ENQTO
        {
            fprintf(yyout, "L%d\tNADA\n", ++rotulo);
            empilha(rotulo, 'r');
        }
      expressao T_FACA
        {
            if (desempilha('t') != LOG)
                yyerror("Incompatibilidade de tipo na repetição");
            fprintf(yyout, "\tDSVF\tL%d\n", ++rotulo);
            empilha(rotulo, 'r');
        }
      bloco_comandos T_FIMENQTO
        {
            /* O laço pode executar zero vezes. */
            desempilha('v');
            int fim = desempilha('r');
            int inicio = desempilha('r');
            fprintf(yyout, "\tDSVS\tL%d\n", inicio);
            fprintf(yyout, "L%d\tNADA\n", fim);
        }
    ;

selecao
    : T_SE expressao T_ENTAO
        {
            if (desempilha('t') != LOG)
                yyerror("Incompatibilidade de tipo na seleção");
            fprintf(yyout, "\tDSVF\tL%d\n", ++rotulo);
            empilha(rotulo, 'r');
        }
      bloco_comandos T_SENAO
        {
            int retorna_entao = desempilha('v');
            int inicio_senao = desempilha('r');
            fprintf(yyout, "\tDSVS\tL%d\n", ++rotulo);
            fprintf(yyout, "L%d\tNADA\n", inicio_senao);
            empilha(retorna_entao, 'v');
            empilha(rotulo, 'r');
        }
      bloco_comandos T_FIMSE
        {
            int retorna_senao = desempilha('v');
            int fim = desempilha('r');
            int retorna_entao = desempilha('v');
            fprintf(yyout, "L%d\tNADA\n", fim);
            if (retorna_entao && retorna_senao) {
                desempilha('v');
                empilha(1, 'v');
            }
        }
    ;

atribuicao
    : T_IDENTIF
        { empilha(busca_variavel(atomo), 'p'); }
      T_ATRIB expressao
        {
            int tipo = desempilha('t');
            int pos = desempilha('p');
            if (tipo != tabsimb[pos].tipo)
                yyerror("Incompatibilidade de tipos na atribuição");
            gera_acesso(yyout, pos, "ARZG", "ARZL");
        }
    ;

retorno
    : T_RETORNE
        {
            if (funcao_atual < 0)
                yyerror("retorne só pode ser usado dentro de função");
        }
      expressao
        {
            const tiptab *funcao = &tabsimb[funcao_atual];
            int quantidade = funcao->quantidade_parametros;
            if (desempilha('t') != funcao->tipo)
                erro_identificador("Tipo incompatível no retorno da função", funcao->nome);
            fprintf(yyout, "\tARZL\t%d\n", -quantidade - 3);
            if (contavar > 0)
                fprintf(yyout, "\tDMEM\t%d\n", contavar);
            fprintf(yyout, "\tRTSP\t%d\n", quantidade);
            desempilha('v');
            empilha(1, 'v');
        }
    ;

expressao
    : expressao T_VEZES expressao
        { testaTipo(INT, INT, INT); fprintf(yyout, "\tMULT\n"); }
    | expressao T_DIV expressao
        { testaTipo(INT, INT, INT); fprintf(yyout, "\tDIVI\n"); }
    | expressao T_MAIS expressao
        { testaTipo(INT, INT, INT); fprintf(yyout, "\tSOMA\n"); }
    | expressao T_MENOS expressao
        { testaTipo(INT, INT, INT); fprintf(yyout, "\tSUBT\n"); }
    | expressao T_MAIOR expressao
        { testaTipo(INT, INT, LOG); fprintf(yyout, "\tCMMA\n"); }
    | expressao T_MENOR expressao
        { testaTipo(INT, INT, LOG); fprintf(yyout, "\tCMME\n"); }
    | expressao T_IGUAL expressao
        { testaTipo(INT, INT, LOG); fprintf(yyout, "\tCMIG\n"); }
    | expressao T_E expressao
        { testaTipo(LOG, LOG, LOG); fprintf(yyout, "\tCONJ\n"); }
    | expressao T_OU expressao
        { testaTipo(LOG, LOG, LOG); fprintf(yyout, "\tDISJ\n"); }
    | termo
    ;

termo
    : T_IDENTIF
        {
            int pos = busca_variavel(atomo);
            gera_acesso(yyout, pos, "CRVG", "CRVL");
            empilha(tabsimb[pos].tipo, 't');
        }
    | T_NUMERO
        {
            gera_constante(yyout, atoi(atomo));
            empilha(INT, 't');
        }
    | T_V
        {
            fprintf(yyout, "\tCRCT\t1\n");
            empilha(LOG, 't');
        }
    | T_F
        {
            fprintf(yyout, "\tCRCT\t0\n");
            empilha(LOG, 't');
        }
    | T_NAO termo
        {
            if (desempilha('t') != LOG)
                yyerror("O operando de NAO precisa ser logico");
            fprintf(yyout, "\tNEGA\n");
            empilha(LOG, 't');
        }
    | T_ABRE expressao T_FECHA
    | chamada
    ;

chamada
    : inicio_chamada argumentos T_FECHA
        {
            int quantidade = desempilha('a');
            int pos = desempilha('p');
            const tiptab *funcao = &tabsimb[pos];
            if (quantidade != funcao->quantidade_parametros)
                erro_identificador("Argumentos insuficientes na chamada da função", funcao->nome);
            fprintf(yyout, "\tSVCP\n\tDSVS\tL%d\n", funcao->end);
            empilha(funcao->tipo, 't');
        }
    ;

/* A posição e a contagem ficam abaixo dos tipos dos argumentos. */
inicio_chamada
    : T_NOME_FUNCAO
        {
            empilha(busca_funcao(atomo), 'p');
            empilha(0, 'a');
            fprintf(yyout, "\tAMEM\t1\n");
        }
      T_ABRE
    ;

argumentos
    : /* vazio */
    | argumentos expressao
        {
            int tipo = desempilha('t');
            int quantidade = desempilha('a');
            int pos = desempilha('p');
            confere_argumento(pos, quantidade, tipo);
            empilha(pos, 'p');
            empilha(quantidade + 1, 'a');
        }
    ;
%%

static void yyerror(const char *mensagem)
{
    fprintf(stderr, "Erro na linha %d.\n  %s\n", nlinha, mensagem);
    exit(10);
}

static const char *nome_token(yysymbol_kind_t token)
{
    static const char *nomes[YYNTOKENS] = {
        [YYSYMBOL_YYEOF] = "fim do arquivo",
        [YYSYMBOL_T_PROG] = "programa",
        [YYSYMBOL_T_INICIO] = "inicio",
        [YYSYMBOL_T_FIM] = "fimprograma",
        [YYSYMBOL_T_IDENTIF] = "identificador",
        [YYSYMBOL_T_NOME_FUNCAO] = "nome de função seguido de '(' sem espaço",
        [YYSYMBOL_T_NUMERO] = "número",
        [YYSYMBOL_T_LEIA] = "leia",
        [YYSYMBOL_T_ESCREVA] = "escreva",
        [YYSYMBOL_T_ENQTO] = "enquanto",
        [YYSYMBOL_T_FACA] = "faca",
        [YYSYMBOL_T_FIMENQTO] = "fimenquanto",
        [YYSYMBOL_T_SE] = "se",
        [YYSYMBOL_T_ENTAO] = "entao",
        [YYSYMBOL_T_SENAO] = "senao",
        [YYSYMBOL_T_FIMSE] = "fimse",
        [YYSYMBOL_T_ATRIB] = "'<-'",
        [YYSYMBOL_T_VEZES] = "'*'",
        [YYSYMBOL_T_DIV] = "div",
        [YYSYMBOL_T_MAIS] = "'+'",
        [YYSYMBOL_T_MENOS] = "'-'",
        [YYSYMBOL_T_MAIOR] = "'>'",
        [YYSYMBOL_T_MENOR] = "'<'",
        [YYSYMBOL_T_IGUAL] = "'='",
        [YYSYMBOL_T_E] = "E",
        [YYSYMBOL_T_OU] = "OU",
        [YYSYMBOL_T_V] = "V",
        [YYSYMBOL_T_F] = "F",
        [YYSYMBOL_T_NAO] = "NAO",
        [YYSYMBOL_T_ABRE] = "'('",
        [YYSYMBOL_T_FECHA] = "')'",
        [YYSYMBOL_T_LOGICO] = "logico",
        [YYSYMBOL_T_INTEIRO] = "inteiro",
        [YYSYMBOL_T_FUNCAO] = "fn",
        [YYSYMBOL_T_FIMFUNCAO] = "fimfn",
        [YYSYMBOL_T_RETORNE] = "retorne"
    };

    if (token >= 0 && token < YYNTOKENS && nomes[token])
        return nomes[token];
    return "símbolo desconhecido";
}

static int yyreport_syntax_error(const yypcontext_t *ctx)
{
    yysymbol_kind_t esperados[YYNTOKENS];
    int quantidade = yypcontext_expected_tokens(ctx, esperados, YYNTOKENS);
    if (quantidade < 0)
        return quantidade;

    fprintf(stderr, "Erro de sintaxe na linha %d.\n  Símbolo encontrado: %s\n",
            nlinha, nome_token(yypcontext_token(ctx)));
    if (quantidade > 0) {
        fprintf(stderr, "  Símbolos esperados: %s", nome_token(esperados[0]));
        for (int i = 1; i < quantidade; i++)
            fprintf(stderr, ", %s", nome_token(esperados[i]));
        fputc('\n', stderr);
    }
    return 0;
}

static int grava_traducao(FILE *codigo, const char *nome)
{
    if (ferror(codigo) || fseek(codigo, 0, SEEK_SET) != 0) {
        fprintf(stderr, "Erro no arquivo temporário da tradução\n");
        return 20;
    }

    FILE *saida = fopen(nome, "w");
    if (!saida) {
        perror(nome);
        return 20;
    }

    char bloco[4096];
    size_t lidos;
    int erro = 0;
    while ((lidos = fread(bloco, 1, sizeof bloco, codigo)) > 0) {
        if (fwrite(bloco, 1, lidos, saida) != lidos) {
            erro = 1;
            break;
        }
    }
    if (fclose(saida) == EOF || ferror(codigo))
        erro = 1;
    if (erro) {
        fprintf(stderr, "Erro ao gravar %s\n", nome);
        return 20;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Uso: %s nomeprograma[.simples]\n", argv[0]);
        return 20;
    }

    const char extensao[] = ".simples";
    size_t base = strlen(argv[1]);
    size_t tamanho_extensao = sizeof extensao - 1;
    if (base >= tamanho_extensao &&
        strcmp(argv[1] + base - tamanho_extensao, extensao) == 0)
        base -= tamanho_extensao;

    char entrada[base + sizeof extensao];
    char saida[base + sizeof ".mvs"];
    memcpy(entrada, argv[1], base);
    strcpy(entrada + base, extensao);
    memcpy(saida, argv[1], base);
    strcpy(saida + base, ".mvs");

    yyin = fopen(entrada, "r");
    if (!yyin) {
        perror(entrada);
        return 20;
    }

    int primeiro = fgetc(yyin);
    if (ferror(yyin)) {
        perror(entrada);
        fclose(yyin);
        return 20;
    }
    if (primeiro != EOF)
        ungetc(primeiro, yyin);

    /* Só abre o .mvs definitivo quando a análise termina com sucesso. */
    yyout = tmpfile();
    if (!yyout) {
        perror("Arquivo temporário da tradução");
        fclose(yyin);
        return 20;
    }

    int resultado = yyparse();
    fclose(yyin);
    int status = resultado ? 10 : grava_traducao(yyout, saida);
    fclose(yyout);
    return status;
}
