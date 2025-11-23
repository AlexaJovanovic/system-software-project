#ifndef FILE_READING_H
#define FILE_READING_H


void proccess_hex_number(int val);

void proccess_symbol_table_header();

void proccess_undefined_symbol_entry();
void proccess_sctn_symbol_entry(int num, int value, int section, char * name);
void proccess_local_symbol_entry(int num, int value, int section, char * name);
void proccess_global_symbol_entry(int num, int value, int section, char * name);

void finish_reading_sym_table();

void proccess_section_header(char * sec_name);

void finish_reading_section();

void proccess_rela_section_header(char * sec_name);

void proccess_abs_rela_table_entry(int offset, int sym_no, int addend);
void proccess_pcrel_rela_table_entry(int offset, int sym_no, int addend);

void finish_reading_rela_section();

#endif