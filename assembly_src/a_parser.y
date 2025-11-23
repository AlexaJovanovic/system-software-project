%{
  #include <iostream>
  using namespace std;
  extern int yylex();

  #include "instruction_handlers.h"
  #include "directive_handlers.h"
  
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

%token DIR_GLOBAL
%token DIR_EXTERN
%token DIR_SECTION
%token DIR_WORD
%token DIR_SKIP
%token DIR_END
%token DIR_ASCII
%token DIR_EQU

%token INST_HALT
%token INST_INT
%token INST_IRET
%token INST_CALL
%token INST_RET
%token INST_JMP
%token INST_JEQ
%token INST_JNE
%token INST_JGT
%token INST_PUSH
%token INST_POP
%token INST_XCHG
%token INST_ADD
%token INST_SUB
%token INST_MUL
%token INST_DIV
%token INST_CMP
%token INST_NOT
%token INST_AND
%token INST_OR
%token INST_XOR
%token INST_TEST
%token INST_SHL
%token INST_SHR
%token INST_LDR
%token INST_STR


%%

lines: line   { line_count++;}
| lines line  { line_count++;}

line: {line_count++;}
  EOL
| instruction EOL
| directive EOL
| LABEL EOL  
| LABEL instruction EOL
| LABEL directive EOL
| end_directive   
| end_directive EOL //mozda ne mora ovo ako process_end_dir uradi exit


symbol_list:
  SYMBOL                  {}
| SYMBOL ',' symbol_list  {}

end_directive:
  DIR_END                   { process_end_dir();      }

directive:  
  DIR_GLOBAL symbol_list    { process_global_dir();   }
| DIR_EXTERN symbol_list    { process_extern_dir();   }
| DIR_SECTION SYMBOL        { process_section_dir();  }
| DIR_WORD word_dir_list    { process_word_dir();     }
| DIR_SKIP NUMBER           { process_skip_dir($2);   }
| DIR_ASCII STRING          { process_ascii_dir($2);  }
| DIR_EQU SYMBOL            { process_equ_dir();      }


word_dir_list:
  SYMBOL                    {}
| NUMBER                    {}
| SYMBOL ',' word_dir_list  {}
| NUMBER ',' word_dir_list  {}

instruction:
  no_arg_instruction
| jump_instruction
| register_instruction
| data_instruction



no_arg_instruction:
  INST_HALT     { process_halt_instr(); }
| INST_IRET     { process_iret_instr(); }
| INST_RET      { process_ret_instr();  }

jump_instruction:
  call_instruction
| jmp_instruction
| jeq_instruction
| jne_instruction
| jgt_instruction

call_instruction:
  INST_CALL NUMBER                          { process_call_imm_lit_instr($2);             }
| INST_CALL SYMBOL                          { process_call_imm_sym_instr();               }
| INST_CALL '%' SYMBOL                      { process_call_sym_pcrel_instr();             }
| INST_CALL '*' NUMBER                      { process_call_mem_lit_instr($3);             }
| INST_CALL '*' SYMBOL                      { process_call_mem_sym_instr();               }
| INST_CALL '*' REG_NUM                     { process_call_regdir_instr($3);              }
| INST_CALL '*' '[' REG_NUM ']'             { process_call_regindir_instr($4);            }
| INST_CALL '*' '[' REG_NUM '+' NUMBER ']'  { process_call_regindir_litoff_instr($4, $6); }
| INST_CALL '*' '[' REG_NUM '+' SYMBOL ']'  { process_call_regindir_symoff_instr($4);     }

jmp_instruction:
  INST_JMP NUMBER                          { process_jmp_imm_lit_instr($2);             }
| INST_JMP SYMBOL                          { process_jmp_imm_sym_instr();               }
| INST_JMP '%' SYMBOL                      { process_jmp_sym_pcrel_instr();             }
| INST_JMP '*' NUMBER                      { process_jmp_mem_lit_instr($3);             }
| INST_JMP '*' SYMBOL                      { process_jmp_mem_sym_instr();               }
| INST_JMP '*' REG_NUM                     { process_jmp_regdir_instr($3);              }
| INST_JMP '*' '[' REG_NUM ']'             { process_jmp_regindir_instr($4);            }
| INST_JMP '*' '[' REG_NUM '+' NUMBER ']'  { process_jmp_regindir_litoff_instr($4, $6); }
| INST_JMP '*' '[' REG_NUM '+' SYMBOL ']'  { process_jmp_regindir_symoff_instr($4);     }

jeq_instruction:
  INST_JEQ NUMBER                          { process_jeq_imm_lit_instr($2);             }
| INST_JEQ SYMBOL                          { process_jeq_imm_sym_instr();               }
| INST_JEQ '%' SYMBOL                      { process_jeq_sym_pcrel_instr();             }
| INST_JEQ '*' NUMBER                      { process_jeq_mem_lit_instr($3);             }
| INST_JEQ '*' SYMBOL                      { process_jeq_mem_sym_instr();               }
| INST_JEQ '*' REG_NUM                     { process_jeq_regdir_instr($3);              }
| INST_JEQ '*' '[' REG_NUM ']'             { process_jeq_regindir_instr($4);            }
| INST_JEQ '*' '[' REG_NUM '+' NUMBER ']'  { process_jeq_regindir_litoff_instr($4, $6); }
| INST_JEQ '*' '[' REG_NUM '+' SYMBOL ']'  { process_jeq_regindir_symoff_instr($4);     }

jne_instruction:
  INST_JNE NUMBER                          { process_jne_imm_lit_instr($2);             }
| INST_JNE SYMBOL                          { process_jne_imm_sym_instr();               }
| INST_JNE '%' SYMBOL                      { process_jne_sym_pcrel_instr();             }
| INST_JNE '*' NUMBER                      { process_jne_mem_lit_instr($3);             }
| INST_JNE '*' SYMBOL                      { process_jne_mem_sym_instr();               }
| INST_JNE '*' REG_NUM                     { process_jne_regdir_instr($3);              }
| INST_JNE '*' '[' REG_NUM ']'             { process_jne_regindir_instr($4);            }
| INST_JNE '*' '[' REG_NUM '+' NUMBER ']'  { process_jne_regindir_litoff_instr($4, $6); }
| INST_JNE '*' '[' REG_NUM '+' SYMBOL ']'  { process_jne_regindir_symoff_instr($4);     }

jgt_instruction:
  INST_JGT NUMBER                          { process_jgt_imm_lit_instr($2);             }
| INST_JGT SYMBOL                          { process_jgt_imm_sym_instr();               }
| INST_JGT '%' SYMBOL                      { process_jgt_sym_pcrel_instr();             }
| INST_JGT '*' NUMBER                      { process_jgt_mem_lit_instr($3);             }
| INST_JGT '*' SYMBOL                      { process_jgt_mem_sym_instr();               }
| INST_JGT '*' REG_NUM                     { process_jgt_regdir_instr($3);              }
| INST_JGT '*' '[' REG_NUM ']'             { process_jgt_regindir_instr($4);            }
| INST_JGT '*' '[' REG_NUM '+' NUMBER ']'  { process_jgt_regindir_litoff_instr($4, $6); }
| INST_JGT '*' '[' REG_NUM '+' SYMBOL ']'  { process_jgt_regindir_symoff_instr($4);     }

data_instruction:
  ldr_instruction
| str_instruction

ldr_instruction:
  INST_LDR REG_NUM ',' '$' NUMBER                 { process_ldr_imm_lit_instr($2, $5);              }
| INST_LDR REG_NUM ',' '$' SYMBOL                 { process_ldr_imm_sym_instr($2);                  }
| INST_LDR REG_NUM ',' NUMBER                     { process_ldr_mem_lit_instr($2, $4);              }
| INST_LDR REG_NUM ',' SYMBOL                     { process_ldr_mem_sym_instr($2);                  }
| INST_LDR REG_NUM ',' '%' SYMBOL                 { process_ldr_sym_pcrel_instr($2);                }
| INST_LDR REG_NUM ',' REG_NUM                    { process_ldr_regdir_instr($2, $4);               }
| INST_LDR REG_NUM ',' '[' REG_NUM ']'            { process_ldr_regindir_instr($2, $5);             }
| INST_LDR REG_NUM ',' '[' REG_NUM '+' NUMBER ']' { process_ldr_regindir_litoff_instr($2, $5, $7);  }
| INST_LDR REG_NUM ',' '[' REG_NUM '+' SYMBOL ']' { process_ldr_regindir_symoff_instr($2, $5);      }

str_instruction:
  INST_STR REG_NUM ',' '$' NUMBER                 { process_str_imm_lit_instr($2, $5);              }
| INST_STR REG_NUM ',' '$' SYMBOL                 { process_str_imm_sym_instr($2);                  }
| INST_STR REG_NUM ',' NUMBER                     { process_str_mem_lit_instr($2, $4);              }
| INST_STR REG_NUM ',' SYMBOL                     { process_str_mem_sym_instr($2);                  }
| INST_STR REG_NUM ',' '%' SYMBOL                 { process_str_sym_pcrel_instr($2);                }
| INST_STR REG_NUM ',' REG_NUM                    { process_str_regdir_instr($2, $4);               }
| INST_STR REG_NUM ',' '[' REG_NUM ']'            { process_str_regindir_instr($2, $5);             }
| INST_STR REG_NUM ',' '[' REG_NUM '+' NUMBER ']' { process_str_regindir_litoff_instr($2, $5, $7);  }
| INST_STR REG_NUM ',' '[' REG_NUM '+' SYMBOL ']' { process_str_regindir_symoff_instr($2, $5);      }


register_instruction: 
  INST_INT REG_NUM              { process_int_instr($2);      }
| INST_PUSH REG_NUM             { process_push_instr($2);     }
| INST_POP REG_NUM              { process_pop_instr($2);      }
| INST_XCHG REG_NUM ',' REG_NUM { process_xchg_instr($2, $4); }
| INST_ADD REG_NUM ',' REG_NUM  { process_add_instr($2, $4);  }
| INST_SUB REG_NUM ',' REG_NUM  { process_sub_instr($2, $4);  }
| INST_MUL REG_NUM ',' REG_NUM  { process_mul_instr($2, $4);  }
| INST_DIV REG_NUM ',' REG_NUM  { process_div_instr($2, $4);  }
| INST_CMP REG_NUM ',' REG_NUM  { process_cmp_instr($2, $4);  }
| INST_NOT REG_NUM              { process_not_instr($2);      }
| INST_AND REG_NUM ',' REG_NUM  { process_and_instr($2, $4);  }
| INST_OR REG_NUM ',' REG_NUM   { process_or_instr($2, $4);   }
| INST_XOR REG_NUM ',' REG_NUM  { process_xor_instr($2, $4);  }
| INST_TEST REG_NUM ',' REG_NUM { process_test_instr($2, $4); }
| INST_SHL REG_NUM ',' REG_NUM  { process_shl_instr($2, $4);  }
| INST_SHR REG_NUM ',' REG_NUM  { process_shr_instr($2, $4);  }

%%
//int main(int, char**) {
  // lex through the input:
//  while (yylex());
//}

void yyerror(const char *s) {
  cout << "Parse error! line: " << line_count << " Message: " << s << endl;
  // might as well halt now:
  exit(-1);
}