%{
  #include <iostream>
  using namespace std;
  extern int yylex();

  #include "file_reading.h"

  void yyerror(const char *s);

  int line_count = 1;
%}


%union {
  int ival;
  int uival;
  float fval;
  char *sval;
}

// Define the "terminal symbol" token types I'm going to use (in CAPS
// by convention), and associate each with a field of the %union:

%token <sval> STRING

%token <sval> LABEL
%token <ival> NUMBER
%token EOL
%token <sval> SYMBOL
%token <ival> REG_NUM

%token <ival> HEX_NUMBER
%token SYMTAB
%token NUM_TEXT
%token VALUE_TEXT
%token TYPE_TEXT
%token BIND_TEXT
%token NDX_TEXT
%token NAME_TEXT
%token UNDEFINED_TEXT

%token SCTN_TEXT
%token NOTYP_TEXT

%token LOC_TEXT
%token GLOB_TEXT

%token RELA_TEXT

%token OFFSET_TEXT
%token SYMBOL_TEXT
%token ADDEND_TEXT

%token ABS_TEXT
%token PCREL_TEXT

%%

input:
symbol_table
sections
rela_sections

symbol_table:
symbol_table_header
symbol_table_entries     { finish_reading_sym_table(); }

symbol_table_header:
'#' '.' SYMTAB
NUM_TEXT VALUE_TEXT TYPE_TEXT BIND_TEXT NDX_TEXT NAME_TEXT { proccess_symbol_table_header();}

symbol_table_entries:
  symbol_table_entrie
| symbol_table_entrie symbol_table_entries

symbol_table_entrie:
  HEX_NUMBER ':' HEX_NUMBER SCTN_TEXT LOC_TEXT HEX_NUMBER UNDEFINED_TEXT  { proccess_undefined_symbol_entry();}
| HEX_NUMBER ':' HEX_NUMBER SCTN_TEXT LOC_TEXT HEX_NUMBER SYMBOL          { proccess_sctn_symbol_entry($1, $3, $6, $7);}
| HEX_NUMBER ':' HEX_NUMBER NOTYP_TEXT LOC_TEXT HEX_NUMBER SYMBOL         { proccess_local_symbol_entry($1, $3, $6, $7); }
| HEX_NUMBER ':' HEX_NUMBER NOTYP_TEXT GLOB_TEXT HEX_NUMBER SYMBOL        { proccess_global_symbol_entry($1, $3, $6, $7);}

sections: section
| sections section

section:
section_header
bytes         { finish_reading_section(); }

section_header:
'#' '.' SYMBOL {proccess_section_header($3); }

bytes: HEX_NUMBER
| HEX_NUMBER bytes

rela_sections:
| rela_section
| rela_sections rela_section

rela_section:
rela_section_header
relocation_table      { finish_reading_rela_section(); }

rela_section_header:
'#' '.' RELA_TEXT '.' SYMBOL
OFFSET_TEXT TYPE_TEXT SYMBOL_TEXT ADDEND_TEXT { proccess_rela_section_header($5);}

relocation_table:
  relocation_table_entrie
| relocation_table_entrie relocation_table

relocation_table_entrie:
  HEX_NUMBER PCREL_TEXT HEX_NUMBER HEX_NUMBER {proccess_pcrel_rela_table_entry($1, $3, $4);}
| HEX_NUMBER ABS_TEXT HEX_NUMBER HEX_NUMBER   {proccess_abs_rela_table_entry($1, $3, $4);}

%%


void yyerror(const char *s) {
  cout << "Parse error! line: " << line_count << " Message: " << s << endl;
  // might as well halt now:
  exit(-1);
}