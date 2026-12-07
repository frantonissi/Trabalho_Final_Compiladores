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

static void yyerror(const char *);

enum { INT = 10, LOG = 20 };
enum { TAMPILHA = 10000, TAMTAB = 100, TAM_NOME = 30 };

static struct {
    int valor;
    char tipo;
} pilha[TAMPILHA];

static int topo = -1;

static void empilha(int valor, char tipo)
{
    if (topo == TAMPILHA - 1)
        yyerror("Pilha semântica cheia");
    pilha[++topo].valor = valor;
    pilha[topo].tipo = tipo;
}

static int desempilha(char tipo)
{
    if (topo == -1)
        yyerror("Pilha semântica vazia");
    if (pilha[topo].tipo != tipo)
        yyerror("Tipo diferente no desempilhamento");
    return pilha[topo--].valor;
}

static void testaTipo(int tipo1, int tipo2, int resultado)
{
    int t2 = desempilha('t');
    int t1 = desempilha('t');

    if (t1 != tipo1 || t2 != tipo2)
        yyerror("Incompatibilidade de tipos na expressão");
    empilha(resultado, 't');
}

typedef enum {
    VAR_GLOBAL,
    VAR_LOCAL,
    PARAMETRO,
    FUNCAO
} Categoria;

typedef struct {
    char nome[TAM_NOME];
    int tipo;
    int end;
    Categoria categoria;
    int quantidade_parametros;
    int tipos_parametros[TAMTAB];
} tiptab;

static tiptab tabsimb[TAMTAB];
static int topotab;
static int inicio_escopo;

static void erro_identificador(const char *mensagem, const char *nome)
{
    char erro[150];
    snprintf(erro, sizeof erro, "%s: '%s'", mensagem, nome);
    yyerror(erro);
}

static int inseresimbolo(const char *nome, int tipo, Categoria categoria, int end)
{
    for (int i = inicio_escopo; i < topotab; i++)
        if (strcmp(nome, tabsimb[i].nome) == 0)
            erro_identificador("Identificador duplicado no mesmo escopo", nome);
    if (topotab == TAMTAB)
        yyerror("Tabela de símbolos cheia");

    int pos = topotab++;
    memset(&tabsimb[pos], 0, sizeof tabsimb[pos]);
    strcpy(tabsimb[pos].nome, nome);
    tabsimb[pos].tipo = tipo;
    tabsimb[pos].categoria = categoria;
    tabsimb[pos].end = end;
    return pos;
}

static int buscasimbolo(const char *nome)
{
    for (int i = topotab - 1; i >= 0; i--)
        if (strcmp(nome, tabsimb[i].nome) == 0)
            return i;
    erro_identificador("Identificador não encontrado", nome);
    return -1;
}

static int busca_variavel(const char *nome)
{
    int pos = buscasimbolo(nome);
    if (tabsimb[pos].categoria == FUNCAO)
        erro_identificador("Função usada como variável", nome);
    return pos;
}

static int busca_funcao(const char *nome)
{
    int pos = buscasimbolo(nome);
    if (tabsimb[pos].categoria != FUNCAO)
        erro_identificador("Identificador não é uma função", nome);
    return pos;
}

static void gera_acesso(FILE *saida, int pos, const char *global, const char *local)
{
    const tiptab *simbolo = &tabsimb[pos];
    const char *instrucao = simbolo->categoria == VAR_GLOBAL ? global : local;
    fprintf(saida, "\t%s\t%d\n", instrucao, simbolo->end);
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

static void confere_argumento(int pos, int indice, int tipo)
{
    const tiptab *funcao = &tabsimb[pos];
    if (indice >= funcao->quantidade_parametros)
        erro_identificador("Argumentos em excesso na chamada da função", funcao->nome);
    if (tipo != funcao->tipos_parametros[indice]) {
        char erro[150];
        snprintf(erro, sizeof erro, "Tipo incompatível no argumento %d da função '%s'",
                 indice + 1, funcao->nome);
        yyerror(erro);
    }
}
