#include <iostream> 
#include "instruction_handlers.h"

#include "section.h"
#include "symbols.h"

#include <string>
#include <cassert>

using namespace std;

// AMs

#define AM_IMMED         0x00
#define AM_REGDIR        0x01
#define AM_REGDIR_OFF    0x05
#define AM_REGINDIR      0x02
#define AM_REGINDIR_OFF  0x03
#define AM_MEM           0x04

// Ups

#define UP_NONE     0x00
#define UP_PREDEC   0x01
#define UP_PREINC   0x02
#define UP_POSTDEC  0x03
#define UP_POSTINC  0x04


typedef struct {
  char InstrDescr;
  char RegsDescr;
  char AddrMode;
  char DataHigh;
  char DataLow;
} Instruction;

Instruction instr;

void proccess_1byte_instr(char instr_descr) {

  instr.InstrDescr = instr_descr;

  //assert(curr_section_num != 0);

  sections[curr_section_num]->write_bytes_at_the_end((char*) &instr, 1);

  location_counter++;

}

void proccess_2byte_instr(char instr_descr, int reg_num_d, int reg_num_s) {

  instr.InstrDescr = instr_descr;

  instr.RegsDescr = (reg_num_d << 4) | (reg_num_s & 0xF);

  sections[curr_section_num]->write_bytes_at_the_end((char*) &instr, 2);

  location_counter = location_counter + 2;

}

void proccess_3byte_instr(char instr_descr, int reg_num_d, int reg_num_s, int Up, int AM) {

  instr.InstrDescr = instr_descr;

  instr.RegsDescr = (reg_num_d << 4) | (reg_num_s & 0xF);

  instr.AddrMode = (Up << 4) | (AM & 0xF);

  sections[curr_section_num]->write_bytes_at_the_end((char*) &instr, 3);

  location_counter = location_counter + 3;
}

void proccess_5byte_instr(char instr_descr, int reg_num_d, int reg_num_s, int Up, int AM, int data) {
  instr.InstrDescr = instr_descr;

  instr.RegsDescr = (reg_num_d << 4) | (reg_num_s & 0xF);

  instr.AddrMode = (Up << 4) | (AM & 0xF);

  instr.DataHigh = data & 0xFF;

  instr.DataLow = (data >> 8) & 0xFF;

  sections[curr_section_num]->write_bytes_at_the_end((char*) &instr, 5);

  location_counter = location_counter + 5;
}

void proccess_instr_with_sym_payload(char instr_descr, int reg_num_d, int reg_num_s, 
  int Up, int AM, bool pc_rel_addresing) {
  
  assert(list_of_symbols_in_line.size() == 1);

  string sym_name = list_of_symbols_in_line.front();
  list_of_symbols_in_line.pop_front();

  int offset = location_counter + 3;

  symbol_table.proccessSymbolReference(sym_name, pc_rel_addresing, offset);

  // bytes where symbol value should be are filled with zeros
  proccess_5byte_instr(instr_descr, reg_num_d, reg_num_s, Up, AM, 0);
}

void process_halt_instr(){ 
  cout << "halt" << '\n';

  proccess_1byte_instr(0x00);

}

void process_int_instr(int reg_num_d){
  cout << "int" << '\n';

  proccess_2byte_instr(0x10, reg_num_d, 0xF);  
}

void process_iret_instr(){ // no args
  cout << "iret" << '\n';

  proccess_1byte_instr(0x20);

} 
void process_call_imm_lit_instr(int literal){ 
  cout << "call" << '\n';
  
  proccess_5byte_instr(0x30, 0xF, 0x0, UP_NONE, AM_IMMED, literal);

}        
void process_call_imm_sym_instr(){
  cout << "call" << '\n';

  proccess_instr_with_sym_payload(0x30, 0xF, 0x0, UP_NONE, AM_IMMED, false);
}          
void process_call_sym_pcrel_instr(){
  cout << "call symbol pc rel" << '\n';

  proccess_instr_with_sym_payload(0x30, 0xF, 7, UP_NONE, AM_REGDIR_OFF, true);
}        
void process_call_mem_lit_instr(int literal){
  cout << "call" << '\n';

  proccess_5byte_instr(0x30, 0xF, 0x0, UP_NONE, AM_MEM, literal);
}        
void process_call_mem_sym_instr(){
  cout << "call" << '\n';

  proccess_instr_with_sym_payload(0x30, 0xF, 0x0, UP_NONE, AM_MEM, false);
}          
void process_call_regdir_instr(int reg_num_s){
  cout << "call" << '\n';

  proccess_3byte_instr(0x30, 0xF, reg_num_s, UP_NONE, AM_REGDIR);
}

void process_call_regindir_instr(int reg_num_s){
  cout << "call" << '\n';

  proccess_3byte_instr(0x30, 0xF, reg_num_s, UP_NONE, AM_REGINDIR);
}       
void process_call_regindir_litoff_instr(int reg_num_s, int literal){
  cout << "call" << '\n';

  proccess_5byte_instr(0x30, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, literal);
}
void process_call_regindir_symoff_instr(int reg_num_s){
  cout << "call" << '\n';

  proccess_instr_with_sym_payload(0x30, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, false);
}


void process_ret_instr(){ // no args
  cout << "ret" << '\n';
  
  proccess_1byte_instr(0x40);
  
}

void process_jmp_imm_lit_instr(int literal) {
  cout << "jmp" << '\n';

  proccess_5byte_instr(0x50, 0xF, 0x0, UP_NONE, AM_IMMED, literal);
}        
void process_jmp_imm_sym_instr() {
  cout << "jmp" << '\n';

  proccess_instr_with_sym_payload(0x50, 0xF, 0x0, UP_NONE, AM_IMMED, false);
}          
void process_jmp_sym_pcrel_instr() {
  cout << "jmp" << '\n';

  proccess_instr_with_sym_payload(0x50, 0xF, 7, UP_NONE, AM_REGDIR_OFF, true);
}        
void process_jmp_mem_lit_instr(int literal) {
  cout << "jmp" << '\n';

  proccess_5byte_instr(0x50, 0xF, 0x0, UP_NONE, AM_MEM, literal);
}        
void process_jmp_mem_sym_instr() {
  cout << "jmp" << '\n';

  proccess_instr_with_sym_payload(0x50, 0xF, 0x0, UP_NONE, AM_MEM, false);
}          
void process_jmp_regdir_instr(int reg_num_s) {
  cout << "jmp" << '\n';

  proccess_3byte_instr(0x50, 0xF, reg_num_s, UP_NONE, AM_REGDIR);
}         
void process_jmp_regindir_instr(int reg_num_s) {
  cout << "jmp" << '\n';

  proccess_3byte_instr(0x50, 0xF, reg_num_s, UP_NONE, AM_REGINDIR);
}       
void process_jmp_regindir_litoff_instr(int reg_num_s, int literal) {
  cout << "jmp" << '\n';

  proccess_5byte_instr(0x50, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, literal);
}
void process_jmp_regindir_symoff_instr(int reg_num_s) {
  cout << "jmp" << '\n';

  proccess_instr_with_sym_payload(0x50, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, false);
}

void process_jeq_imm_lit_instr(int literal) {
  cout << "jeq" << '\n';
 
  proccess_5byte_instr(0x51, 0xF, 0x0, UP_NONE, AM_IMMED, literal);
}        
void process_jeq_imm_sym_instr() {
  cout << "jeq" << '\n';

  proccess_instr_with_sym_payload(0x51, 0xF, 0x0, UP_NONE, AM_IMMED, false);
}          
void process_jeq_sym_pcrel_instr() {
  cout << "jeq" << '\n';

  proccess_instr_with_sym_payload(0x51, 0xF, 7, UP_NONE, AM_REGDIR_OFF, true);
}        
void process_jeq_mem_lit_instr(int literal) {
  cout << "jeq" << '\n';

  proccess_5byte_instr(0x51, 0xF, 0x0, UP_NONE, AM_MEM, literal);
}        
void process_jeq_mem_sym_instr() {
  cout << "jeq" << '\n';

  proccess_instr_with_sym_payload(0x51, 0xF, 0x0, UP_NONE, AM_MEM, false);
}          
void process_jeq_regdir_instr(int reg_num_s) {
  cout << "jeq" << '\n';

  proccess_3byte_instr(0x51, 0xF, reg_num_s, UP_NONE, AM_REGDIR);
}         
void process_jeq_regindir_instr(int reg_num_s) {
  cout << "jeq" << '\n';

  proccess_3byte_instr(0x51, 0xF, reg_num_s, UP_NONE, AM_REGINDIR);
}       
void process_jeq_regindir_litoff_instr(int reg_num_s, int literal) {
  cout << "jeq" << '\n';

  proccess_5byte_instr(0x51, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, literal);
}
void process_jeq_regindir_symoff_instr(int reg_num_s) {
  cout << "jeq" << '\n';

  proccess_instr_with_sym_payload(0x51, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, false);
}

void process_jne_imm_lit_instr(int literal) {
  cout << "jne" << '\n';
 
  proccess_5byte_instr(0x52, 0xF, 0x0, UP_NONE, AM_IMMED, literal);
}        
void process_jne_imm_sym_instr() {
  cout << "jne" << '\n';

  proccess_instr_with_sym_payload(0x52, 0xF, 0x0, UP_NONE, AM_IMMED, false);
}          
void process_jne_sym_pcrel_instr() {
  cout << "jne" << '\n';

  proccess_instr_with_sym_payload(0x52, 0xF, 7, UP_NONE, AM_REGDIR_OFF, true);
}        
void process_jne_mem_lit_instr(int literal) {
  cout << "jne" << '\n';

  proccess_5byte_instr(0x52, 0xF, 0x0, UP_NONE, AM_MEM, literal);
}        
void process_jne_mem_sym_instr() {
  cout << "jne" << '\n';

  proccess_instr_with_sym_payload(0x52, 0xF, 0x0, UP_NONE, AM_MEM, false);
}          
void process_jne_regdir_instr(int reg_num_s) {
  cout << "jne" << '\n';

  proccess_3byte_instr(0x52, 0xF, reg_num_s, UP_NONE, AM_REGDIR);
}         
void process_jne_regindir_instr(int reg_num_s) {
  cout << "jne" << '\n';

  proccess_3byte_instr(0x52, 0xF, reg_num_s, UP_NONE, AM_REGINDIR);
}       
void process_jne_regindir_litoff_instr(int reg_num_s, int literal) {
  cout << "jne" << '\n';

  proccess_5byte_instr(0x52, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, literal);
}
void process_jne_regindir_symoff_instr(int reg_num_s) {
  cout << "jne" << '\n';

  proccess_instr_with_sym_payload(0x52, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, false);
}

void process_jgt_imm_lit_instr(int literal) {
  cout << "jgt" << '\n';
 
  proccess_5byte_instr(0x53, 0xF, 0x0, UP_NONE, AM_IMMED, literal);
}        
void process_jgt_imm_sym_instr() {
  cout << "jgt" << '\n';

  proccess_instr_with_sym_payload(0x53, 0xF, 0x0, UP_NONE, AM_IMMED, false);
}          
void process_jgt_sym_pcrel_instr() {
  cout << "jgt" << '\n';

  proccess_instr_with_sym_payload(0x53, 0xF, 7, UP_NONE, AM_REGDIR_OFF, true);
}        
void process_jgt_mem_lit_instr(int literal) {
  cout << "jgt" << '\n';

  proccess_5byte_instr(0x53, 0xF, 0x0, UP_NONE, AM_MEM, literal);
}        
void process_jgt_mem_sym_instr() {
  cout << "jgt" << '\n';

  proccess_instr_with_sym_payload(0x53, 0xF, 0x0, UP_NONE, AM_MEM, false);
}          
void process_jgt_regdir_instr(int reg_num_s) {
  cout << "jgt" << '\n';

  proccess_3byte_instr(0x53, 0xF, reg_num_s, UP_NONE, AM_REGDIR);
}         
void process_jgt_regindir_instr(int reg_num_s) {
  cout << "jgt" << '\n';

  proccess_3byte_instr(0x53, 0xF, reg_num_s, UP_NONE, AM_REGINDIR);
}       
void process_jgt_regindir_litoff_instr(int reg_num_s, int literal) {
  cout << "jgt" << '\n';

  proccess_5byte_instr(0x53, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, literal);
}
void process_jgt_regindir_symoff_instr(int reg_num_s) {
  cout << "jgt" << '\n';

  proccess_instr_with_sym_payload(0x53, 0xF, reg_num_s, UP_NONE, AM_REGINDIR_OFF, false);
}

void process_push_instr(int reg_num_d){
  cout << "push" << '\n';

  // actully using store instruction
  
  proccess_3byte_instr(0xB0, reg_num_d, 6, UP_PREDEC, AM_REGINDIR);
}

void process_pop_instr(int reg_num_d){
  cout << "pop" << '\n';
  
  // actully using load instruction

  proccess_3byte_instr(0xA0, reg_num_d, 6, UP_POSTINC, AM_REGINDIR);
}

void process_xchg_instr(int reg_num_d, int reg_num_s){
  cout << "xchg" << '\n';

  proccess_2byte_instr(0x60, reg_num_d, reg_num_s);
}

void process_add_instr(int reg_num_d, int reg_num_s){
  cout << "add" << '\n';
  
  proccess_2byte_instr(0x70, reg_num_d, reg_num_s);
}

void process_sub_instr(int reg_num_d, int reg_num_s){
  cout << "sub" << '\n';
  
  proccess_2byte_instr(0x71, reg_num_d, reg_num_s);
}

void process_mul_instr(int reg_num_d, int reg_num_s){
  cout << "mul" << '\n';
  
  proccess_2byte_instr(0x72, reg_num_d, reg_num_s);
}

void process_div_instr(int reg_num_d, int reg_num_s){
  cout << "div" << '\n';
  
  proccess_2byte_instr(0x73, reg_num_d, reg_num_s);
}

void process_cmp_instr(int reg_num_d, int reg_num_s){
  cout << "cmp" << '\n';
  
  proccess_2byte_instr(0x74, reg_num_d, reg_num_s);
}

void process_not_instr(int reg_num_d){
  cout << "not" << '\n';
  
  proccess_2byte_instr(0x80, reg_num_d, 0x0);
}

void process_and_instr(int reg_num_d, int reg_num_s){
  cout << "and" << '\n';
  
  proccess_2byte_instr(0x81, reg_num_d, reg_num_s);
}

void process_or_instr(int reg_num_d, int reg_num_s){
  cout << "or" << '\n';
  
  proccess_2byte_instr(0x82, reg_num_d, reg_num_s);
}

void process_xor_instr(int reg_num_d, int reg_num_s){
  cout << "xor" << '\n';
  
  proccess_2byte_instr(0x83, reg_num_d, reg_num_s);
}

void process_test_instr(int reg_num_d, int reg_num_s){
  cout << "test" << '\n';
  
  proccess_2byte_instr(0x84, reg_num_d, reg_num_s);
}

void process_shl_instr(int reg_num_d, int reg_num_s){
  cout << "shl" << '\n';
  
  proccess_2byte_instr(0x90, reg_num_d, reg_num_s);
}

void process_shr_instr(int reg_num_d, int reg_num_s){
  cout << "shr" << '\n';
  
  proccess_2byte_instr(0x91, reg_num_d, reg_num_s);
}

void process_ldr_imm_lit_instr(int reg_num_d, int literal) {
  cout << "ldr" << '\n';
 
  proccess_5byte_instr(0xA0, reg_num_d, 0x0, UP_NONE, AM_IMMED, literal);
}             
void process_ldr_imm_sym_instr(int reg_num_d) {
  cout << "ldr" << '\n';

  proccess_instr_with_sym_payload(0xA0, reg_num_d, 0x0, UP_NONE, AM_IMMED, false);
}                 
void process_ldr_mem_lit_instr(int reg_num_d, int literal) {
  cout << "ldr" << '\n';

  proccess_5byte_instr(0xA0, reg_num_d, 0x0, UP_NONE, AM_MEM, literal);
}             
void process_ldr_mem_sym_instr(int reg_num_d) {
  cout << "ldr" << '\n';

  proccess_instr_with_sym_payload(0xA0, reg_num_d, 0x0, UP_NONE, AM_MEM, false);
}                 
void process_ldr_sym_pcrel_instr(int reg_num_d) {
  cout << "ldr" << '\n';

  proccess_instr_with_sym_payload(0xA0, reg_num_d, 7, UP_NONE, AM_REGINDIR_OFF, true);
}               
void process_ldr_regdir_instr(int reg_num_d, int reg_num_s) {
  cout << "ldr" << '\n';

  proccess_3byte_instr(0xA0, reg_num_d, reg_num_s, UP_NONE, AM_REGDIR);
}                  
void process_ldr_regindir_instr(int reg_num_d, int reg_num_s) {
  cout << "ldr" << '\n';

  proccess_3byte_instr(0xA0, reg_num_d, reg_num_s, UP_NONE, AM_REGINDIR);
}            
void process_ldr_regindir_litoff_instr(int reg_num_d, int reg_num_s, int literal) {
  cout << "ldr" << '\n';

  proccess_5byte_instr(0xA0, reg_num_d, reg_num_s, UP_NONE, AM_REGINDIR_OFF, literal);
} 
void process_ldr_regindir_symoff_instr(int reg_num_d, int reg_num_s) {
  cout << "ldr" << '\n';

  proccess_instr_with_sym_payload(0xA0, reg_num_d, reg_num_s, UP_NONE, AM_REGINDIR_OFF, false);
}     

void process_str_imm_lit_instr(int reg_num_d, int literal) {
  cout << "str" << '\n';
  cout << "ERROR STORE INSTRUCTION WITH IMMEDIATE ADDRESSING MODE\n";
  exit(-2);
  proccess_5byte_instr(0xB0, reg_num_d, 0x0, UP_NONE, AM_IMMED, literal);
}             
void process_str_imm_sym_instr(int reg_num_d) {
  cout << "str" << '\n';

  cout << "ERROR STORE INSTRUCTION WITH IMMEDIATE ADDRESSING MODE\n";
  exit(-2);

  proccess_instr_with_sym_payload(0xB0, reg_num_d, 0x0, UP_NONE, AM_IMMED, false);
}                 
void process_str_mem_lit_instr(int reg_num_d, int literal) {
  cout << "str" << '\n';

  proccess_5byte_instr(0xB0, reg_num_d, 0x0, UP_NONE, AM_MEM, literal);
}             
void process_str_mem_sym_instr(int reg_num_d) {
  cout << "str" << '\n';

  proccess_instr_with_sym_payload(0xB0, reg_num_d, 0x0, UP_NONE, AM_MEM, false);
}                 
void process_str_sym_pcrel_instr(int reg_num_d) {
  cout << "str" << '\n';

  proccess_instr_with_sym_payload(0xB0, reg_num_d, 7, UP_NONE, AM_REGINDIR_OFF, true);
}               
void process_str_regdir_instr(int reg_num_d, int reg_num_s) {
  cout << "str" << '\n';

  proccess_3byte_instr(0xB0, reg_num_d, reg_num_s, UP_NONE, AM_REGDIR);
}                  
void process_str_regindir_instr(int reg_num_d, int reg_num_s) {
  cout << "str" << '\n';

  proccess_3byte_instr(0xB0, reg_num_d, reg_num_s, UP_NONE, AM_REGINDIR);
}            
void process_str_regindir_litoff_instr(int reg_num_d, int reg_num_s, int literal) {
  cout << "str" << '\n';

  proccess_5byte_instr(0xB0, reg_num_d, reg_num_s, UP_NONE, AM_REGINDIR_OFF, literal);
} 
void process_str_regindir_symoff_instr(int reg_num_d, int reg_num_s) {
  cout << "str" << '\n';

  proccess_instr_with_sym_payload(0xB0, reg_num_d, reg_num_s, UP_NONE, AM_REGINDIR_OFF, false);
}     
