/* A Bison parser, made by GNU Bison 3.5.1.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2020 Free Software Foundation,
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
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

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

/* Undocumented macros, especially those whose name start with YY_,
   are private implementation details.  Do not rely on them.  */

#ifndef YY_YY_A_PARSER_TAB_H_INCLUDED
# define YY_YY_A_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token type.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    STRING = 258,
    LABEL = 259,
    NUMBER = 260,
    EOL = 261,
    SYMBOL = 262,
    REG_NUM = 263,
    DIR_GLOBAL = 264,
    DIR_EXTERN = 265,
    DIR_SECTION = 266,
    DIR_WORD = 267,
    DIR_SKIP = 268,
    DIR_END = 269,
    DIR_ASCII = 270,
    DIR_EQU = 271,
    INST_HALT = 272,
    INST_INT = 273,
    INST_IRET = 274,
    INST_CALL = 275,
    INST_RET = 276,
    INST_JMP = 277,
    INST_JEQ = 278,
    INST_JNE = 279,
    INST_JGT = 280,
    INST_PUSH = 281,
    INST_POP = 282,
    INST_XCHG = 283,
    INST_ADD = 284,
    INST_SUB = 285,
    INST_MUL = 286,
    INST_DIV = 287,
    INST_CMP = 288,
    INST_NOT = 289,
    INST_AND = 290,
    INST_OR = 291,
    INST_XOR = 292,
    INST_TEST = 293,
    INST_SHL = 294,
    INST_SHR = 295,
    INST_LDR = 296,
    INST_STR = 297
  };
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 15 "a_parser.y"

  int ival;
  int uival;
  float fval;
  char *sval;

#line 107 "a_parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;

int yyparse (void);

#endif /* !YY_YY_A_PARSER_TAB_H_INCLUDED  */
