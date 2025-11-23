%{
#include "a_parser.tab.h" 
#include <iostream>

#include "symbols.h"
#include "directive_handlers.h"
using namespace std;

%}


%%

".global"           { return DIR_GLOBAL;   }
".extern"           { return DIR_EXTERN;   }
".section"          { return DIR_SECTION;  }
".word"             { processing_word_dir = true ; return DIR_WORD;     }
".skip"             { return DIR_SKIP;     }   
".end"              { return DIR_END;      }
".ascii"            { return DIR_ASCII;    }
".equ"              { return DIR_EQU;      } 

"halt"              { return INST_HALT;    }
"int"               { return INST_INT;     }
"iret"              { return INST_IRET;    }
"call"              { return INST_CALL;    }
"ret"               { return INST_RET;     }
"jmp"               { return INST_JMP;     }
"jeq"               { return INST_JEQ;     }
"jne"               { return INST_JNE;     }
"jgt"               { return INST_JGT;     }
"push"              { return INST_PUSH;    }
"pop"               { return INST_POP;     }
"xchg"              { return INST_XCHG;    }
"add"               { return INST_ADD;     }
"sub"               { return INST_SUB;     }
"mul"               { return INST_MUL;     }
"div"               { return INST_DIV;     }
"cmp"               { return INST_CMP;     }
"not"               { return INST_NOT;     }
"and"               { return INST_AND;     }
"or"                { return INST_OR;      }
"xor"               { return INST_XOR;     }
"test"              { return INST_TEST;    }
"shl"               { return INST_SHL;     }
"shr"               { return INST_SHR;     }
"ldr"               { return INST_LDR;     }
"str"               { return INST_STR;     }

[#].*[\n]                   { return EOL; }
["].*["]                    { yylval.sval = strdup(yytext); return STRING; }
\n                          { return EOL; }
r[0-7]                      { yylval.ival = atoi(yytext+1); return REG_NUM; }
[a-zA-Z_][a-zA-Z0-9_]*      { register_symbol(yytext); 
                              if (processing_word_dir) proccess_symbol_in_word_dir();
                              return SYMBOL; }
[a-zA-Z_][a-zA-Z0-9_]*[:]   { register_label(yytext); return LABEL; }
[-]?[0-9]+                  { yylval.ival = atoi(yytext); 
                                if (processing_word_dir) proccess_literal_in_word_dir(yylval.ival); 
                                return NUMBER; }
0x[0-9A-F]+                 { sscanf(yytext, "%x", &yylval.ival);
                                if (processing_word_dir) proccess_literal_in_word_dir(yylval.ival);
                                return NUMBER; }
[,]                         { return ',';       }
[[]                         { return '[';       }
[]]                         { return ']';       }
[*]                         { return '*';       }
[%]                         { return '%';       }
[$]                         { return '$';       }
[+]                         { return '+';       }
[-]                         { return '-';       }
[(]                         { return '(';       }
[)]                         { return ')';       }
[ \t\r]          {} /* skip whitespace eventualno treba [ \t\n] */    



%%

int yywrap(void){return 1;}