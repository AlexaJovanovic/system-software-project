%{
#include "l_parser.tab.h"
#include <iostream>

#include "file_reading.h"

using namespace std;

%}


%%


"symtab"  {return SYMTAB;}
"Num"     {return NUM_TEXT;}
"Value"   {return VALUE_TEXT;  }
"Type"    {return TYPE_TEXT;}
"Bind"    {return BIND_TEXT;}
"Ndx"     {return NDX_TEXT;}
"Name"    {return NAME_TEXT;}
"UNDEFINED"    {return UNDEFINED_TEXT;}

"SCTN"    {return SCTN_TEXT;}
"NOTYP"   {return NOTYP_TEXT;}

"LOC"     {return LOC_TEXT;}
"GLOB"    {return GLOB_TEXT;}

"rela"    {return RELA_TEXT;}
"Offset"  {return OFFSET_TEXT;}
"Symbol"  {return SYMBOL_TEXT;}
"Addend"  {return ADDEND_TEXT;}

"ABS"     {return ABS_TEXT;}
"PCREL"   {return PCREL_TEXT;}

[0-9a-fA-F]+                { sscanf(yytext, "%x", &yylval.ival); proccess_hex_number(yylval.ival); return HEX_NUMBER; }
[.]                         { return '.';       }
[#]                         { return '#';       }
[+]                         { return '+';       }
[-]                         { return '-';       }
[a-zA-Z_][a-zA-Z0-9_]*      { yylval.sval = strdup(yytext); return SYMBOL; }
[:]                         { return ':'; }
[ \t\r\n]          {} /* skip whitespace eventualno treba [ \t\n] */    



%%

int yywrap(void){return 1;}