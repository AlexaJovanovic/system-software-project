#ifndef DIRECTIVE_HANDLERS_H
#define DIRECTIVE_HANDLERS_H



// A nivo

void process_global_dir();

void process_extern_dir();

void process_section_dir();

extern bool processing_word_dir;
void proccess_symbol_in_word_dir();
void proccess_literal_in_word_dir(int literal);
void process_word_dir();

void process_skip_dir(int literal);

void process_end_dir();


// B   nivo

void process_ascii_dir(char * str);


// C   nivo

void process_equ_dir();


#endif