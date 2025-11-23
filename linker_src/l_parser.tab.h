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

#ifndef YY_YY_L_PARSER_TAB_H_INCLUDED
# define YY_YY_L_PARSER_TAB_H_INCLUDED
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
    HEX_NUMBER = 264,
    SYMTAB = 265,
    NUM_TEXT = 266,
    VALUE_TEXT = 267,
    TYPE_TEXT = 268,
    BIND_TEXT = 269,
    NDX_TEXT = 270,
    NAME_TEXT = 271,
    UNDEFINED_TEXT = 272,
    SCTN_TEXT = 273,
    NOTYP_TEXT = 274,
    LOC_TEXT = 275,
    GLOB_TEXT = 276,
    RELA_TEXT = 277,
    OFFSET_TEXT = 278,
    SYMBOL_TEXT = 279,
    ADDEND_TEXT = 280,
    ABS_TEXT = 281,
    PCREL_TEXT = 282
  };
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 14 "l_parser.y"

  int ival;
  int uival;
  float fval;
  char *sval;

#line 92 "l_parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;

int yyparse (void);

#endif /* !YY_YY_L_PARSER_TAB_H_INCLUDED  */
