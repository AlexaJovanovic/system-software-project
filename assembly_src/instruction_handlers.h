#ifndef INSTRUCTION_HANDLERS_H
#define INSTRUCTION_HANDLERS_H

 
void process_halt_instr(); // no args

void process_int_instr(int reg_num_d);

void process_iret_instr(); // no args

void process_call_imm_lit_instr(int literal);        
void process_call_imm_sym_instr();          
void process_call_sym_pcrel_instr();        
void process_call_mem_lit_instr(int literal);        
void process_call_mem_sym_instr();          
void process_call_regdir_instr(int reg_num_s);         
void process_call_regindir_instr(int reg_num_s);       
void process_call_regindir_litoff_instr(int reg_num_s, int literal);
void process_call_regindir_symoff_instr(int reg_num_s);

void process_ret_instr(); // no args

void process_jmp_imm_lit_instr(int literal);        
void process_jmp_imm_sym_instr();          
void process_jmp_sym_pcrel_instr();        
void process_jmp_mem_lit_instr(int literal);        
void process_jmp_mem_sym_instr();          
void process_jmp_regdir_instr(int reg_num_s);         
void process_jmp_regindir_instr(int reg_num_s);       
void process_jmp_regindir_litoff_instr(int reg_num_s, int literal);
void process_jmp_regindir_symoff_instr(int reg_num_s);

void process_jeq_imm_lit_instr(int literal);        
void process_jeq_imm_sym_instr();          
void process_jeq_sym_pcrel_instr();        
void process_jeq_mem_lit_instr(int literal);        
void process_jeq_mem_sym_instr();          
void process_jeq_regdir_instr(int reg_num_s);         
void process_jeq_regindir_instr(int reg_num_s);       
void process_jeq_regindir_litoff_instr(int reg_num_s, int literal);
void process_jeq_regindir_symoff_instr(int reg_num_s);

void process_jne_imm_lit_instr(int literal);        
void process_jne_imm_sym_instr();          
void process_jne_sym_pcrel_instr();        
void process_jne_mem_lit_instr(int literal);        
void process_jne_mem_sym_instr();          
void process_jne_regdir_instr(int reg_num_s);         
void process_jne_regindir_instr(int reg_num_s);       
void process_jne_regindir_litoff_instr(int reg_num_s, int literal);
void process_jne_regindir_symoff_instr(int reg_num_s);

void process_jgt_imm_lit_instr(int literal);        
void process_jgt_imm_sym_instr();          
void process_jgt_sym_pcrel_instr();        
void process_jgt_mem_lit_instr(int literal);        
void process_jgt_mem_sym_instr();          
void process_jgt_regdir_instr(int reg_num_s);         
void process_jgt_regindir_instr(int reg_num_s);       
void process_jgt_regindir_litoff_instr(int reg_num_s, int literal);
void process_jgt_regindir_symoff_instr(int reg_num_s);

void process_push_instr(int reg_num_d);

void process_pop_instr(int reg_num_d);

void process_xchg_instr(int reg_num_d, int reg_num_s);

void process_add_instr(int reg_num_d, int reg_num_s);

void process_sub_instr(int reg_num_d, int reg_num_s);

void process_mul_instr(int reg_num_d, int reg_num_s);

void process_div_instr(int reg_num_d, int reg_num_s);

void process_cmp_instr(int reg_num_d, int reg_num_s);

void process_not_instr(int reg_num_d);

void process_and_instr(int reg_num_d, int reg_num_s);

void process_or_instr(int reg_num_d, int reg_num_s);

void process_xor_instr(int reg_num_d, int reg_num_s);

void process_test_instr(int reg_num_d, int reg_num_s);

void process_shl_instr(int reg_num_d, int reg_num_s);

void process_shr_instr(int reg_num_d, int reg_num_s);

void process_ldr_imm_lit_instr(int reg_num_d, int literal);             
void process_ldr_imm_sym_instr(int reg_num_d);                 
void process_ldr_mem_lit_instr(int reg_num_d, int literal);             
void process_ldr_mem_sym_instr(int reg_num_d);                 
void process_ldr_sym_pcrel_instr(int reg_num_d);               
void process_ldr_regdir_instr(int reg_num_d, int reg_num_s);                  
void process_ldr_regindir_instr(int reg_num_d, int reg_num_s);            
void process_ldr_regindir_litoff_instr(int reg_num_d, int reg_num_s, int literal); 
void process_ldr_regindir_symoff_instr(int reg_num_d, int reg_num_s);     

void process_str_imm_lit_instr(int reg_num_d, int literal);             
void process_str_imm_sym_instr(int reg_num_d);                 
void process_str_mem_lit_instr(int reg_num_d, int literal);             
void process_str_mem_sym_instr(int reg_num_d);                 
void process_str_sym_pcrel_instr(int reg_num_d);               
void process_str_regdir_instr(int reg_num_d, int reg_num_s);                  
void process_str_regindir_instr(int reg_num_d, int reg_num_s);            
void process_str_regindir_litoff_instr(int reg_num_d, int reg_num_s, int literal); 
void process_str_regindir_symoff_instr(int reg_num_d, int reg_num_s);     


#endif