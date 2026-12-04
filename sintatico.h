/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_SINTATICO_H_INCLUDED
# define YY_YY_SINTATICO_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 37 "sintatico.y"

    enum { TAM_NOME = 30 };

    typedef enum { INT, LOG } Tipo;

    typedef struct {
        int funcao;
        int quantidade;
    } Chamada;

#line 60 "sintatico.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "fim do arquivo"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    T_PROG = 258,                  /* "programa"  */
    T_INICIO = 259,                /* "inicio"  */
    T_FIM = 260,                   /* "fimprograma"  */
    T_IDENTIF = 261,               /* "identificador"  */
    T_NOME_FUNCAO = 262,           /* "nome de função seguido de '(' sem espaço"  */
    T_LEIA = 263,                  /* "leia"  */
    T_ESCREVA = 264,               /* "escreva"  */
    T_ENQTO = 265,                 /* "enquanto"  */
    T_FACA = 266,                  /* "faca"  */
    T_FIMENQTO = 267,              /* "fimenquanto"  */
    T_SE = 268,                    /* "se"  */
    T_ENTAO = 269,                 /* "entao"  */
    T_SENAO = 270,                 /* "senao"  */
    T_FIMSE = 271,                 /* "fimse"  */
    T_ATRIB = 272,                 /* "<-"  */
    T_VEZES = 273,                 /* "*"  */
    T_DIV = 274,                   /* "div"  */
    T_MAIS = 275,                  /* "+"  */
    T_MENOS = 276,                 /* "-"  */
    T_MAIOR = 277,                 /* ">"  */
    T_MENOR = 278,                 /* "<"  */
    T_IGUAL = 279,                 /* "="  */
    T_E = 280,                     /* "E"  */
    T_OU = 281,                    /* "OU"  */
    T_V = 282,                     /* "V"  */
    T_F = 283,                     /* "F"  */
    T_NUMERO = 284,                /* "número"  */
    T_NAO = 285,                   /* "NAO"  */
    T_ABRE = 286,                  /* "("  */
    T_FECHA = 287,                 /* ")"  */
    T_LOGICO = 288,                /* "logico"  */
    T_INTEIRO = 289,               /* "inteiro"  */
    T_FUNCAO = 290,                /* "fn"  */
    T_FIMFUNCAO = 291,             /* "fimfn"  */
    T_RETORNE = 292                /* "retorne"  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 48 "sintatico.y"

    char nome[TAM_NOME];
    int numero;
    Tipo tipo;
    Chamada chamada;

#line 121 "sintatico.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_SINTATICO_H_INCLUDED  */
