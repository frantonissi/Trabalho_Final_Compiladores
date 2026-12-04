/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "sintatico.y"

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

#line 107 "sintatico.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "sintatico.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "fim do arquivo"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_T_PROG = 3,                     /* "programa"  */
  YYSYMBOL_T_INICIO = 4,                   /* "inicio"  */
  YYSYMBOL_T_FIM = 5,                      /* "fimprograma"  */
  YYSYMBOL_T_IDENTIF = 6,                  /* "identificador"  */
  YYSYMBOL_T_NOME_FUNCAO = 7,              /* "nome de função seguido de '(' sem espaço"  */
  YYSYMBOL_T_LEIA = 8,                     /* "leia"  */
  YYSYMBOL_T_ESCREVA = 9,                  /* "escreva"  */
  YYSYMBOL_T_ENQTO = 10,                   /* "enquanto"  */
  YYSYMBOL_T_FACA = 11,                    /* "faca"  */
  YYSYMBOL_T_FIMENQTO = 12,                /* "fimenquanto"  */
  YYSYMBOL_T_SE = 13,                      /* "se"  */
  YYSYMBOL_T_ENTAO = 14,                   /* "entao"  */
  YYSYMBOL_T_SENAO = 15,                   /* "senao"  */
  YYSYMBOL_T_FIMSE = 16,                   /* "fimse"  */
  YYSYMBOL_T_ATRIB = 17,                   /* "<-"  */
  YYSYMBOL_T_VEZES = 18,                   /* "*"  */
  YYSYMBOL_T_DIV = 19,                     /* "div"  */
  YYSYMBOL_T_MAIS = 20,                    /* "+"  */
  YYSYMBOL_T_MENOS = 21,                   /* "-"  */
  YYSYMBOL_T_MAIOR = 22,                   /* ">"  */
  YYSYMBOL_T_MENOR = 23,                   /* "<"  */
  YYSYMBOL_T_IGUAL = 24,                   /* "="  */
  YYSYMBOL_T_E = 25,                       /* "E"  */
  YYSYMBOL_T_OU = 26,                      /* "OU"  */
  YYSYMBOL_T_V = 27,                       /* "V"  */
  YYSYMBOL_T_F = 28,                       /* "F"  */
  YYSYMBOL_T_NUMERO = 29,                  /* "número"  */
  YYSYMBOL_T_NAO = 30,                     /* "NAO"  */
  YYSYMBOL_T_ABRE = 31,                    /* "("  */
  YYSYMBOL_T_FECHA = 32,                   /* ")"  */
  YYSYMBOL_T_LOGICO = 33,                  /* "logico"  */
  YYSYMBOL_T_INTEIRO = 34,                 /* "inteiro"  */
  YYSYMBOL_T_FUNCAO = 35,                  /* "fn"  */
  YYSYMBOL_T_FIMFUNCAO = 36,               /* "fimfn"  */
  YYSYMBOL_T_RETORNE = 37,                 /* "retorne"  */
  YYSYMBOL_YYACCEPT = 38,                  /* $accept  */
  YYSYMBOL_programa = 39,                  /* programa  */
  YYSYMBOL_40_1 = 40,                      /* $@1  */
  YYSYMBOL_41_2 = 41,                      /* $@2  */
  YYSYMBOL_42_3 = 42,                      /* $@3  */
  YYSYMBOL_variaveis = 43,                 /* variaveis  */
  YYSYMBOL_lista_variaveis = 44,           /* lista_variaveis  */
  YYSYMBOL_tipo = 45,                      /* tipo  */
  YYSYMBOL_funcoes = 46,                   /* funcoes  */
  YYSYMBOL_funcao = 47,                    /* funcao  */
  YYSYMBOL_48_4 = 48,                      /* $@4  */
  YYSYMBOL_cabecalho_funcao = 49,          /* cabecalho_funcao  */
  YYSYMBOL_50_5 = 50,                      /* $@5  */
  YYSYMBOL_parametros = 51,                /* parametros  */
  YYSYMBOL_lista_comandos = 52,            /* lista_comandos  */
  YYSYMBOL_comando = 53,                   /* comando  */
  YYSYMBOL_leitura = 54,                   /* leitura  */
  YYSYMBOL_escrita = 55,                   /* escrita  */
  YYSYMBOL_repeticao = 56,                 /* repeticao  */
  YYSYMBOL_57_6 = 57,                      /* @6  */
  YYSYMBOL_58_7 = 58,                      /* @7  */
  YYSYMBOL_selecao = 59,                   /* selecao  */
  YYSYMBOL_60_8 = 60,                      /* @8  */
  YYSYMBOL_61_9 = 61,                      /* @9  */
  YYSYMBOL_atribuicao = 62,                /* atribuicao  */
  YYSYMBOL_retorno = 63,                   /* retorno  */
  YYSYMBOL_64_10 = 64,                     /* $@10  */
  YYSYMBOL_expressao = 65,                 /* expressao  */
  YYSYMBOL_termo = 66,                     /* termo  */
  YYSYMBOL_chamada = 67,                   /* chamada  */
  YYSYMBOL_argumentos = 68                 /* argumentos  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
# define YYCOPY_NEEDED 1
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   160

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  38
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  31
/* YYNRULES -- Number of rules.  */
#define YYNRULES  58
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  102

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   292


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   109,   109,   111,   116,   108,   129,   130,   134,   135,
     139,   140,   144,   145,   150,   149,   168,   167,   184,   185,
     194,   195,   199,   200,   201,   202,   203,   204,   208,   217,
     222,   227,   221,   242,   249,   241,   262,   273,   272,   292,
     293,   294,   295,   296,   297,   298,   299,   300,   301,   305,
     311,   316,   321,   326,   333,   334,   338,   350,   355
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "fim do arquivo", "error", "invalid token", "programa", "inicio",
  "fimprograma", "identificador",
  "nome de função seguido de '(' sem espaço", "leia", "escreva",
  "enquanto", "faca", "fimenquanto", "se", "entao", "senao", "fimse", "<-",
  "*", "div", "+", "-", ">", "<", "=", "E", "OU", "V", "F", "número",
  "NAO", "(", ")", "logico", "inteiro", "fn", "fimfn", "retorne",
  "$accept", "programa", "$@1", "$@2", "$@3", "variaveis",
  "lista_variaveis", "tipo", "funcoes", "funcao", "$@4",
  "cabecalho_funcao", "$@5", "parametros", "lista_comandos", "comando",
  "leitura", "escrita", "repeticao", "@6", "@7", "selecao", "@8", "@9",
  "atribuicao", "retorno", "$@10", "expressao", "termo", "chamada",
  "argumentos", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-40)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
       1,    17,    24,   -40,   -40,   -40,   -25,   -40,   -40,   -40,
      21,    38,    12,   -40,   -40,   -40,   -25,   -40,   -40,   -40,
      41,    16,     9,   -40,   -40,   -40,    28,    46,    70,   -40,
      70,   -40,   -40,   -40,   -40,   -40,   -40,   -40,   -40,    22,
     -40,    70,   -40,   -40,    25,   -40,   -40,   -40,    70,    70,
     131,   -40,   -40,    76,    70,   122,    70,   -40,    -3,   131,
     -40,   -40,   107,    70,    70,    70,    70,    70,    70,    70,
      70,    70,   -40,   131,    98,   -40,   131,   126,   -40,   -40,
     -40,   -40,    -7,    -7,    11,    11,    92,    69,    69,   -40,
     -40,   -40,    62,   -40,    49,   -40,    57,   -40,   -40,   -40,
      65,   -40
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     2,     1,     6,     3,    10,    11,    12,
       7,     0,     0,     9,     8,     4,     0,    13,     6,    20,
       0,     0,     0,    16,    14,     5,     0,     0,     0,    30,
       0,    37,    21,    22,    23,    24,    25,    26,    27,     0,
      20,     0,    28,    49,     0,    51,    52,    50,     0,     0,
      29,    48,    55,     0,     0,     0,     0,    18,     0,    36,
      57,    53,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    56,    58,     0,    33,    38,     0,    15,    54,
      39,    40,    41,    42,    43,    44,    45,    46,    47,    31,
      20,    17,     0,    20,     0,    19,     0,    34,    32,    20,
       0,    35
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -40,   -40,   -40,   -40,   -40,    54,   -40,   -16,   -40,   -40,
     -40,   -40,   -40,   -40,   -39,   -40,   -40,   -40,   -40,   -40,
     -40,   -40,   -40,   -40,   -40,   -40,   -40,   -28,    31,   -40,
     -40
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,     5,     9,    19,     6,    10,    11,    12,    17,
      40,    18,    39,    77,    22,    32,    33,    34,    35,    54,
      93,    36,    90,    99,    37,    38,    56,    50,    51,    52,
      53
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      20,    58,    55,    26,     1,    27,    28,    29,     7,     8,
      30,    63,    64,    59,    25,    26,    15,    27,    28,    29,
      24,    62,    30,     3,     4,    73,    74,    13,    76,    63,
      64,    65,    66,    78,    31,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    14,    41,    31,    16,    23,     7,
       8,    94,    42,    57,    96,    26,    60,    27,    28,    29,
     100,    92,    30,    26,    97,    27,    28,    29,    95,    98,
      30,    26,    21,    27,    28,    29,    43,    44,    30,    61,
       0,   101,    43,    44,     0,     0,    31,    63,    64,    65,
      66,    67,    68,    69,    31,     0,     0,    45,    46,    47,
      48,    49,    31,    45,    46,    47,    48,    49,    72,    89,
      63,    64,    65,    66,    67,    68,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    63,    64,    65,    66,    67,
      68,    69,    70,    71,     0,     0,    75,     0,     0,    79,
      63,    64,    65,    66,    67,    68,    69,    70,    71,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    91,     7,
       8
};

static const yytype_int8 yycheck[] =
{
      16,    40,    30,     6,     3,     8,     9,    10,    33,    34,
      13,    18,    19,    41,     5,     6,     4,     8,     9,    10,
       4,    49,    13,     6,     0,    53,    54,     6,    56,    18,
      19,    20,    21,    36,    37,    63,    64,    65,    66,    67,
      68,    69,    70,    71,     6,    17,    37,    35,     7,    33,
      34,    90,     6,    31,    93,     6,    31,     8,     9,    10,
      99,    77,    13,     6,    15,     8,     9,    10,     6,    12,
      13,     6,    18,     8,     9,    10,     6,     7,    13,    48,
      -1,    16,     6,     7,    -1,    -1,    37,    18,    19,    20,
      21,    22,    23,    24,    37,    -1,    -1,    27,    28,    29,
      30,    31,    37,    27,    28,    29,    30,    31,    32,    11,
      18,    19,    20,    21,    22,    23,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    -1,    -1,    14,    -1,    -1,    32,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    32,    33,
      34
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    39,     6,     0,    40,    43,    33,    34,    41,
      44,    45,    46,     6,     6,     4,    35,    47,    49,    42,
      45,    43,    52,     7,     4,     5,     6,     8,     9,    10,
      13,    37,    53,    54,    55,    56,    59,    62,    63,    50,
      48,    17,     6,     6,     7,    27,    28,    29,    30,    31,
      65,    66,    67,    68,    57,    65,    64,    31,    52,    65,
      31,    66,    65,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    32,    65,    65,    14,    65,    51,    36,    32,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    11,
      60,    32,    45,    58,    52,     6,    52,    15,    12,    61,
      52,    16
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    38,    40,    41,    42,    39,    43,    43,    44,    44,
      45,    45,    46,    46,    48,    47,    50,    49,    51,    51,
      52,    52,    53,    53,    53,    53,    53,    53,    54,    55,
      57,    58,    56,    60,    61,    59,    62,    64,    63,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    66,
      66,    66,    66,    66,    66,    66,    67,    68,    68
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     0,    10,     0,     2,     2,     2,
       1,     1,     0,     2,     0,     6,     0,     7,     0,     3,
       0,     2,     1,     1,     1,     1,     1,     1,     2,     2,
       0,     0,     7,     0,     0,     9,     3,     0,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     1,     1,
       1,     1,     1,     2,     3,     1,     2,     2,     2
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        YY_LAC_DISCARD ("YYBACKUP");                              \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Given a state stack such that *YYBOTTOM is its bottom, such that
   *YYTOP is either its top or is YYTOP_EMPTY to indicate an empty
   stack, and such that *YYCAPACITY is the maximum number of elements it
   can hold without a reallocation, make sure there is enough room to
   store YYADD more elements.  If not, allocate a new stack using
   YYSTACK_ALLOC, copy the existing elements, and adjust *YYBOTTOM,
   *YYTOP, and *YYCAPACITY to reflect the new capacity and memory
   location.  If *YYBOTTOM != YYBOTTOM_NO_FREE, then free the old stack
   using YYSTACK_FREE.  Return 0 if successful or if no reallocation is
   required.  Return YYENOMEM if memory is exhausted.  */
static int
yy_lac_stack_realloc (YYPTRDIFF_T *yycapacity, YYPTRDIFF_T yyadd,
#if YYDEBUG
                      char const *yydebug_prefix,
                      char const *yydebug_suffix,
#endif
                      yy_state_t **yybottom,
                      yy_state_t *yybottom_no_free,
                      yy_state_t **yytop, yy_state_t *yytop_empty)
{
  YYPTRDIFF_T yysize_old =
    *yytop == yytop_empty ? 0 : *yytop - *yybottom + 1;
  YYPTRDIFF_T yysize_new = yysize_old + yyadd;
  if (*yycapacity < yysize_new)
    {
      YYPTRDIFF_T yyalloc = 2 * yysize_new;
      yy_state_t *yybottom_new;
      /* Use YYMAXDEPTH for maximum stack size given that the stack
         should never need to grow larger than the main state stack
         needs to grow without LAC.  */
      if (YYMAXDEPTH < yysize_new)
        {
          YYDPRINTF ((stderr, "%smax size exceeded%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (YYMAXDEPTH < yyalloc)
        yyalloc = YYMAXDEPTH;
      yybottom_new =
        YY_CAST (yy_state_t *,
                 YYSTACK_ALLOC (YY_CAST (YYSIZE_T,
                                         yyalloc * YYSIZEOF (*yybottom_new))));
      if (!yybottom_new)
        {
          YYDPRINTF ((stderr, "%srealloc failed%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (*yytop != yytop_empty)
        {
          YYCOPY (yybottom_new, *yybottom, yysize_old);
          *yytop = yybottom_new + (yysize_old - 1);
        }
      if (*yybottom != yybottom_no_free)
        YYSTACK_FREE (*yybottom);
      *yybottom = yybottom_new;
      *yycapacity = yyalloc;
    }
  return 0;
}

/* Establish the initial context for the current lookahead if no initial
   context is currently established.

   We define a context as a snapshot of the parser stacks.  We define
   the initial context for a lookahead as the context in which the
   parser initially examines that lookahead in order to select a
   syntactic action.  Thus, if the lookahead eventually proves
   syntactically unacceptable (possibly in a later context reached via a
   series of reductions), the initial context can be used to determine
   the exact set of tokens that would be syntactically acceptable in the
   lookahead's place.  Moreover, it is the context after which any
   further semantic actions would be erroneous because they would be
   determined by a syntactically unacceptable token.

   YY_LAC_ESTABLISH should be invoked when a reduction is about to be
   performed in an inconsistent state (which, for the purposes of LAC,
   includes consistent states that don't know they're consistent because
   their default reductions have been disabled).  Iff there is a
   lookahead token, it should also be invoked before reporting a syntax
   error.  This latter case is for the sake of the debugging output.

   For parse.lac=full, the implementation of YY_LAC_ESTABLISH is as
   follows.  If no initial context is currently established for the
   current lookahead, then check if that lookahead can eventually be
   shifted if syntactic actions continue from the current context.
   Report a syntax error if it cannot.  */
#define YY_LAC_ESTABLISH                                                \
do {                                                                    \
  if (!yy_lac_established)                                              \
    {                                                                   \
      YYDPRINTF ((stderr,                                               \
                  "LAC: initial context established for %s\n",          \
                  yysymbol_name (yytoken)));                            \
      yy_lac_established = 1;                                           \
      switch (yy_lac (yyesa, &yyes, &yyes_capacity, yyssp, yytoken))    \
        {                                                               \
        case YYENOMEM:                                                  \
          YYNOMEM;                                                      \
        case 1:                                                         \
          goto yyerrlab;                                                \
        }                                                               \
    }                                                                   \
} while (0)

/* Discard any previous initial lookahead context because of Event,
   which may be a lookahead change or an invalidation of the currently
   established initial context for the current lookahead.

   The most common example of a lookahead change is a shift.  An example
   of both cases is syntax error recovery.  That is, a syntax error
   occurs when the lookahead is syntactically erroneous for the
   currently established initial context, so error recovery manipulates
   the parser stacks to try to find a new initial context in which the
   current lookahead is syntactically acceptable.  If it fails to find
   such a context, it discards the lookahead.  */
#if YYDEBUG
# define YY_LAC_DISCARD(Event)                                           \
do {                                                                     \
  if (yy_lac_established)                                                \
    {                                                                    \
      YYDPRINTF ((stderr, "LAC: initial context discarded due to "       \
                  Event "\n"));                                          \
      yy_lac_established = 0;                                            \
    }                                                                    \
} while (0)
#else
# define YY_LAC_DISCARD(Event) yy_lac_established = 0
#endif

/* Given the stack whose top is *YYSSP, return 0 iff YYTOKEN can
   eventually (after perhaps some reductions) be shifted, return 1 if
   not, or return YYENOMEM if memory is exhausted.  As preconditions and
   postconditions: *YYES_CAPACITY is the allocated size of the array to
   which *YYES points, and either *YYES = YYESA or *YYES points to an
   array allocated with YYSTACK_ALLOC.  yy_lac may overwrite the
   contents of either array, alter *YYES and *YYES_CAPACITY, and free
   any old *YYES other than YYESA.  */
static int
yy_lac (yy_state_t *yyesa, yy_state_t **yyes,
        YYPTRDIFF_T *yyes_capacity, yy_state_t *yyssp, yysymbol_kind_t yytoken)
{
  yy_state_t *yyes_prev = yyssp;
  yy_state_t *yyesp = yyes_prev;
  /* Reduce until we encounter a shift and thereby accept the token.  */
  YYDPRINTF ((stderr, "LAC: checking lookahead %s:", yysymbol_name (yytoken)));
  if (yytoken == YYSYMBOL_YYUNDEF)
    {
      YYDPRINTF ((stderr, " Always Err\n"));
      return 1;
    }
  while (1)
    {
      int yyrule = yypact[+*yyesp];
      if (yypact_value_is_default (yyrule)
          || (yyrule += yytoken) < 0 || YYLAST < yyrule
          || yycheck[yyrule] != yytoken)
        {
          /* Use the default action.  */
          yyrule = yydefact[+*yyesp];
          if (yyrule == 0)
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
        }
      else
        {
          /* Use the action from yytable.  */
          yyrule = yytable[yyrule];
          if (yytable_value_is_error (yyrule))
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
          if (0 < yyrule)
            {
              YYDPRINTF ((stderr, " S%d\n", yyrule));
              return 0;
            }
          yyrule = -yyrule;
        }
      /* By now we know we have to simulate a reduce.  */
      YYDPRINTF ((stderr, " R%d", yyrule - 1));
      {
        /* Pop the corresponding number of values from the stack.  */
        YYPTRDIFF_T yylen = yyr2[yyrule];
        /* First pop from the LAC stack as many tokens as possible.  */
        if (yyesp != yyes_prev)
          {
            YYPTRDIFF_T yysize = yyesp - *yyes + 1;
            if (yylen < yysize)
              {
                yyesp -= yylen;
                yylen = 0;
              }
            else
              {
                yyesp = yyes_prev;
                yylen -= yysize;
              }
          }
        /* Only afterwards look at the main stack.  */
        if (yylen)
          yyesp = yyes_prev -= yylen;
      }
      /* Push the resulting state of the reduction.  */
      {
        yy_state_fast_t yystate;
        {
          const int yylhs = yyr1[yyrule] - YYNTOKENS;
          const int yyi = yypgoto[yylhs] + *yyesp;
          yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyesp
                     ? yytable[yyi]
                     : yydefgoto[yylhs]);
        }
        if (yyesp == yyes_prev)
          {
            yyesp = *yyes;
            YY_IGNORE_USELESS_CAST_BEGIN
            *yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        else
          {
            if (yy_lac_stack_realloc (yyes_capacity, 1,
#if YYDEBUG
                                      " (", ")",
#endif
                                      yyes, yyesa, &yyesp, yyes_prev))
              {
                YYDPRINTF ((stderr, "\n"));
                return YYENOMEM;
              }
            YY_IGNORE_USELESS_CAST_BEGIN
            *++yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        YYDPRINTF ((stderr, " G%d", yystate));
      }
    }
}

/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yy_state_t *yyesa;
  yy_state_t **yyes;
  YYPTRDIFF_T *yyes_capacity;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;

  int yyx;
  for (yyx = 0; yyx < YYNTOKENS; ++yyx)
    {
      yysymbol_kind_t yysym = YY_CAST (yysymbol_kind_t, yyx);
      if (yysym != YYSYMBOL_YYerror && yysym != YYSYMBOL_YYUNDEF)
        switch (yy_lac (yyctx->yyesa, yyctx->yyes, yyctx->yyes_capacity, yyctx->yyssp, yysym))
          {
          case YYENOMEM:
            return YYENOMEM;
          case 1:
            continue;
          default:
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = yysym;
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




/* The kind of the lookahead of this context.  */
static yysymbol_kind_t
yypcontext_token (const yypcontext_t *yyctx) YY_ATTRIBUTE_UNUSED;

static yysymbol_kind_t
yypcontext_token (const yypcontext_t *yyctx)
{
  return yyctx->yytoken;
}

/* The location of the lookahead of this context.  */
static YYLTYPE *
yypcontext_location (const yypcontext_t *yyctx) YY_ATTRIBUTE_UNUSED;

static YYLTYPE *
yypcontext_location (const yypcontext_t *yyctx)
{
  return yyctx->yylloc;
}

/* User defined function to report a syntax error.  */
static int
yyreport_syntax_error (const yypcontext_t *yyctx);

/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

    yy_state_t yyesa[20];
    yy_state_t *yyes = yyesa;
    YYPTRDIFF_T yyes_capacity = 20 < YYMAXDEPTH ? 20 : YYMAXDEPTH;

  /* Whether LAC context is established.  A Boolean.  */
  int yy_lac_established = 0;
  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    {
      YY_LAC_ESTABLISH;
      goto yydefault;
    }
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      YY_LAC_ESTABLISH;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  YY_LAC_DISCARD ("shift");
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  {
    int yychar_backup = yychar;
    switch (yyn)
      {
  case 2: /* $@1: %empty  */
#line 109 "sintatico.y"
        { fprintf(yyout, "\tINPP\n"); }
#line 1664 "sintatico.c"
    break;

  case 3: /* $@2: %empty  */
#line 111 "sintatico.y"
        {
            if (total_globais)
                fprintf(yyout, "\tAMEM\t%d\n", total_globais);
        }
#line 1673 "sintatico.c"
    break;

  case 4: /* $@3: %empty  */
#line 116 "sintatico.y"
        {
            if (rotulo)
                fprintf(yyout, "L0\tNADA\n");
        }
#line 1682 "sintatico.c"
    break;

  case 5: /* programa: "programa" "identificador" $@1 variaveis $@2 funcoes "inicio" $@3 lista_comandos "fimprograma"  */
#line 121 "sintatico.y"
        {
            if (total_globais)
                fprintf(yyout, "\tDMEM\t%d\n", total_globais);
            fprintf(yyout, "\tFIMP\n");
        }
#line 1692 "sintatico.c"
    break;

  case 8: /* lista_variaveis: tipo "identificador"  */
#line 134 "sintatico.y"
                                         { declara_variavel((yyvsp[0].nome), (yyvsp[-1].tipo), (yylsp[0]).first_line); (yyval.tipo) = (yyvsp[-1].tipo); }
#line 1698 "sintatico.c"
    break;

  case 9: /* lista_variaveis: lista_variaveis "identificador"  */
#line 135 "sintatico.y"
                                         { declara_variavel((yyvsp[0].nome), (yyvsp[-1].tipo), (yylsp[0]).first_line); (yyval.tipo) = (yyvsp[-1].tipo); }
#line 1704 "sintatico.c"
    break;

  case 10: /* tipo: "logico"  */
#line 139 "sintatico.y"
                                         { (yyval.tipo) = LOG; }
#line 1710 "sintatico.c"
    break;

  case 11: /* tipo: "inteiro"  */
#line 140 "sintatico.y"
                                         { (yyval.tipo) = INT; }
#line 1716 "sintatico.c"
    break;

  case 14: /* $@4: %empty  */
#line 150 "sintatico.y"
        {
            fprintf(yyout, "L%d\tENSP\n", tabsimb[funcao_atual].endereco);
            if (total_locais)
                fprintf(yyout, "\tAMEM\t%d\n", total_locais);
        }
#line 1726 "sintatico.c"
    break;

  case 15: /* funcao: cabecalho_funcao variaveis "inicio" $@4 lista_comandos "fimfn"  */
#line 156 "sintatico.y"
        {
            if (!(yyvsp[-1].numero))
                erro_identificador((yylsp[0]).first_line, "Função pode chegar a fimfn sem executar retorne",
                                   tabsimb[funcao_atual].nome);
            total_simbolos = inicio_escopo;
            inicio_escopo = 0;
            funcao_atual = -1;
        }
#line 1739 "sintatico.c"
    break;

  case 16: /* $@5: %empty  */
#line 168 "sintatico.y"
        {
            if (!rotulo)
                fprintf(yyout, "\tDSVS\tL0\n");
            funcao_atual = insere_simbolo((yyvsp[0].nome), (yyvsp[-1].tipo), FUNCAO, ++rotulo, (yylsp[0]).first_line);
            inicio_escopo = total_simbolos;
            total_locais = 0;
        }
#line 1751 "sintatico.c"
    break;

  case 17: /* cabecalho_funcao: "fn" tipo "nome de função seguido de '(' sem espaço" $@5 "(" parametros ")"  */
#line 176 "sintatico.y"
        {
            int quantidade = tabsimb[funcao_atual].quantidade_parametros;
            for (int i = 0; i < quantidade; i++)
                tabsimb[inicio_escopo + i].endereco = i - quantidade - 2;
        }
#line 1761 "sintatico.c"
    break;

  case 19: /* parametros: parametros tipo "identificador"  */
#line 186 "sintatico.y"
        {
            insere_simbolo((yyvsp[0].nome), (yyvsp[-1].tipo), PARAMETRO, 0, (yylsp[0]).first_line);
            Simbolo *funcao = &tabsimb[funcao_atual];
            funcao->tipos_parametros[funcao->quantidade_parametros++] = (yyvsp[-1].tipo);
        }
#line 1771 "sintatico.c"
    break;

  case 20: /* lista_comandos: %empty  */
#line 194 "sintatico.y"
                                         { (yyval.numero) = 0; }
#line 1777 "sintatico.c"
    break;

  case 21: /* lista_comandos: lista_comandos comando  */
#line 195 "sintatico.y"
                                         { (yyval.numero) = (yyvsp[-1].numero) || (yyvsp[0].numero); }
#line 1783 "sintatico.c"
    break;

  case 22: /* comando: leitura  */
#line 199 "sintatico.y"
                                         { (yyval.numero) = 0; }
#line 1789 "sintatico.c"
    break;

  case 23: /* comando: escrita  */
#line 200 "sintatico.y"
                                         { (yyval.numero) = 0; }
#line 1795 "sintatico.c"
    break;

  case 24: /* comando: repeticao  */
#line 201 "sintatico.y"
                                         { (yyval.numero) = 0; }
#line 1801 "sintatico.c"
    break;

  case 25: /* comando: selecao  */
#line 202 "sintatico.y"
                                         { (yyval.numero) = (yyvsp[0].numero); }
#line 1807 "sintatico.c"
    break;

  case 26: /* comando: atribuicao  */
#line 203 "sintatico.y"
                                         { (yyval.numero) = 0; }
#line 1813 "sintatico.c"
    break;

  case 27: /* comando: retorno  */
#line 204 "sintatico.y"
                                         { (yyval.numero) = 1; }
#line 1819 "sintatico.c"
    break;

  case 28: /* leitura: "leia" "identificador"  */
#line 209 "sintatico.y"
        {
            int posicao = busca_variavel((yyvsp[0].nome), (yylsp[0]).first_line);
            fprintf(yyout, "\tLEIA\n");
            gera_acesso(yyout, posicao, "ARZG", "ARZL");
        }
#line 1829 "sintatico.c"
    break;

  case 29: /* escrita: "escreva" expressao  */
#line 217 "sintatico.y"
                                         { fprintf(yyout, "\tESCR\n"); }
#line 1835 "sintatico.c"
    break;

  case 30: /* @6: %empty  */
#line 222 "sintatico.y"
                {
            (yyval.numero) = ++rotulo;
            fprintf(yyout, "L%d\tNADA\n", (yyval.numero));
        }
#line 1844 "sintatico.c"
    break;

  case 31: /* @7: %empty  */
#line 227 "sintatico.y"
                {
            if ((yyvsp[-1].tipo) != LOG)
                erro_na_linha((yylsp[-1]).first_line, "Incompatibilidade de tipo na repetição");
            (yyval.numero) = ++rotulo;
            fprintf(yyout, "\tDSVF\tL%d\n", (yyval.numero));
        }
#line 1855 "sintatico.c"
    break;

  case 32: /* repeticao: "enquanto" @6 expressao "faca" @7 lista_comandos "fimenquanto"  */
#line 234 "sintatico.y"
        {
            fprintf(yyout, "\tDSVS\tL%d\n", (yyvsp[-5].numero));
            fprintf(yyout, "L%d\tNADA\n", (yyvsp[-2].numero));
        }
#line 1864 "sintatico.c"
    break;

  case 33: /* @8: %empty  */
#line 242 "sintatico.y"
                {
            if ((yyvsp[-1].tipo) != LOG)
                erro_na_linha((yylsp[-1]).first_line, "Incompatibilidade de tipo na seleção");
            (yyval.numero) = ++rotulo;
            fprintf(yyout, "\tDSVF\tL%d\n", (yyval.numero));
        }
#line 1875 "sintatico.c"
    break;

  case 34: /* @9: %empty  */
#line 249 "sintatico.y"
                {
            (yyval.numero) = ++rotulo;
            fprintf(yyout, "\tDSVS\tL%d\n", (yyval.numero));
            fprintf(yyout, "L%d\tNADA\n", (yyvsp[-2].numero));
        }
#line 1885 "sintatico.c"
    break;

  case 35: /* selecao: "se" expressao "entao" @8 lista_comandos "senao" @9 lista_comandos "fimse"  */
#line 255 "sintatico.y"
        {
            fprintf(yyout, "L%d\tNADA\n", (yyvsp[-2].numero));
            (yyval.numero) = (yyvsp[-4].numero) && (yyvsp[-1].numero);
        }
#line 1894 "sintatico.c"
    break;

  case 36: /* atribuicao: "identificador" "<-" expressao  */
#line 263 "sintatico.y"
        {
            int posicao = busca_variavel((yyvsp[-2].nome), (yylsp[-2]).first_line);
            if ((yyvsp[0].tipo) != tabsimb[posicao].tipo)
                erro_na_linha((yylsp[-1]).first_line, "Incompatibilidade de tipos na atribuição");
            gera_acesso(yyout, posicao, "ARZG", "ARZL");
        }
#line 1905 "sintatico.c"
    break;

  case 37: /* $@10: %empty  */
#line 273 "sintatico.y"
        {
            if (funcao_atual < 0)
                erro_na_linha((yylsp[0]).first_line, "retorne só pode ser usado dentro de função");
        }
#line 1914 "sintatico.c"
    break;

  case 38: /* retorno: "retorne" $@10 expressao  */
#line 278 "sintatico.y"
        {
            const Simbolo *funcao = &tabsimb[funcao_atual];
            int quantidade = funcao->quantidade_parametros;
            if ((yyvsp[0].tipo) != funcao->tipo)
                erro_identificador((yylsp[-2]).first_line, "Tipo incompatível no retorno da função",
                                   funcao->nome);
            fprintf(yyout, "\tARZL\t%d\n", -quantidade - 3);
            if (total_locais)
                fprintf(yyout, "\tDMEM\t%d\n", total_locais);
            fprintf(yyout, "\tRTSP\t%d\n", quantidade);
        }
#line 1930 "sintatico.c"
    break;

  case 39: /* expressao: expressao "*" expressao  */
#line 292 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), INT, INT, "MULT", (yylsp[-1]).first_line); }
#line 1936 "sintatico.c"
    break;

  case 40: /* expressao: expressao "div" expressao  */
#line 293 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), INT, INT, "DIVI", (yylsp[-1]).first_line); }
#line 1942 "sintatico.c"
    break;

  case 41: /* expressao: expressao "+" expressao  */
#line 294 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), INT, INT, "SOMA", (yylsp[-1]).first_line); }
#line 1948 "sintatico.c"
    break;

  case 42: /* expressao: expressao "-" expressao  */
#line 295 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), INT, INT, "SUBT", (yylsp[-1]).first_line); }
#line 1954 "sintatico.c"
    break;

  case 43: /* expressao: expressao ">" expressao  */
#line 296 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), INT, LOG, "CMMA", (yylsp[-1]).first_line); }
#line 1960 "sintatico.c"
    break;

  case 44: /* expressao: expressao "<" expressao  */
#line 297 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), INT, LOG, "CMME", (yylsp[-1]).first_line); }
#line 1966 "sintatico.c"
    break;

  case 45: /* expressao: expressao "=" expressao  */
#line 298 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), INT, LOG, "CMIG", (yylsp[-1]).first_line); }
#line 1972 "sintatico.c"
    break;

  case 46: /* expressao: expressao "E" expressao  */
#line 299 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), LOG, LOG, "CONJ", (yylsp[-1]).first_line); }
#line 1978 "sintatico.c"
    break;

  case 47: /* expressao: expressao "OU" expressao  */
#line 300 "sintatico.y"
                                         { (yyval.tipo) = gera_operacao(yyout, (yyvsp[-2].tipo), (yyvsp[0].tipo), LOG, LOG, "DISJ", (yylsp[-1]).first_line); }
#line 1984 "sintatico.c"
    break;

  case 48: /* expressao: termo  */
#line 301 "sintatico.y"
                                        { (yyval.tipo) = (yyvsp[0].tipo); }
#line 1990 "sintatico.c"
    break;

  case 49: /* termo: "identificador"  */
#line 306 "sintatico.y"
        {
            int posicao = busca_variavel((yyvsp[0].nome), (yylsp[0]).first_line);
            gera_acesso(yyout, posicao, "CRVG", "CRVL");
            (yyval.tipo) = tabsimb[posicao].tipo;
        }
#line 2000 "sintatico.c"
    break;

  case 50: /* termo: "número"  */
#line 312 "sintatico.y"
        {
            gera_constante(yyout, (yyvsp[0].numero));
            (yyval.tipo) = INT;
        }
#line 2009 "sintatico.c"
    break;

  case 51: /* termo: "V"  */
#line 317 "sintatico.y"
        {
            fprintf(yyout, "\tCRCT\t1\n");
            (yyval.tipo) = LOG;
        }
#line 2018 "sintatico.c"
    break;

  case 52: /* termo: "F"  */
#line 322 "sintatico.y"
        {
            fprintf(yyout, "\tCRCT\t0\n");
            (yyval.tipo) = LOG;
        }
#line 2027 "sintatico.c"
    break;

  case 53: /* termo: "NAO" termo  */
#line 327 "sintatico.y"
        {
            if ((yyvsp[0].tipo) != LOG)
                erro_na_linha((yylsp[-1]).first_line, "O operando de NAO precisa ser logico");
            fprintf(yyout, "\tNEGA\n");
            (yyval.tipo) = LOG;
        }
#line 2038 "sintatico.c"
    break;

  case 54: /* termo: "(" expressao ")"  */
#line 333 "sintatico.y"
                                         { (yyval.tipo) = (yyvsp[-1].tipo); }
#line 2044 "sintatico.c"
    break;

  case 55: /* termo: chamada  */
#line 334 "sintatico.y"
                                         { (yyval.tipo) = (yyvsp[0].tipo); }
#line 2050 "sintatico.c"
    break;

  case 56: /* chamada: argumentos ")"  */
#line 339 "sintatico.y"
        {
            const Simbolo *funcao = &tabsimb[(yyvsp[-1].chamada).funcao];
            if ((yyvsp[-1].chamada).quantidade != funcao->quantidade_parametros)
                erro_identificador((yylsp[0]).first_line, "Argumentos insuficientes na chamada da função",
                                   funcao->nome);
            fprintf(yyout, "\tSVCP\n\tDSVS\tL%d\n", funcao->endereco);
            (yyval.tipo) = funcao->tipo;
        }
#line 2063 "sintatico.c"
    break;

  case 57: /* argumentos: "nome de função seguido de '(' sem espaço" "("  */
#line 351 "sintatico.y"
        {
            (yyval.chamada) = (Chamada){ .funcao = busca_funcao((yyvsp[-1].nome), (yylsp[-1]).first_line), .quantidade = 0 };
            fprintf(yyout, "\tAMEM\t1\n");
        }
#line 2072 "sintatico.c"
    break;

  case 58: /* argumentos: argumentos expressao  */
#line 356 "sintatico.y"
        {
            (yyval.chamada) = (yyvsp[-1].chamada);
            confere_argumento(&(yyval.chamada), (yyvsp[0].tipo), (yylsp[0]).first_line);
        }
#line 2081 "sintatico.c"
    break;


#line 2085 "sintatico.c"

        default: break;
      }
    if (yychar_backup != yychar)
      YY_LAC_DISCARD ("yychar change");
  }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yyesa, &yyes, &yyes_capacity, yytoken, &yylloc};
        if (yychar != YYEMPTY)
          YY_LAC_ESTABLISH;
        if (yyreport_syntax_error (&yyctx) == 2)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  /* If the stack popping above didn't lose the initial context for the
     current lookahead token, the shift below will for sure.  */
  YY_LAC_DISCARD ("error recovery");

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yyes != yyesa)
    YYSTACK_FREE (yyes);

  return yyresult;
}

#line 361 "sintatico.y"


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
