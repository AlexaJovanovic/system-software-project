#include <iostream>
#include <assert.h>

#include "section.h"
#include "symbols.h"

using namespace std;

#include <fstream>
extern ofstream outout_text_file;

// A nivo

void process_global_dir(){
  cout << "global" << '\n';
  
  assert(list_of_symbols_in_line.size() > 0);

  while (list_of_symbols_in_line.size() > 0) {
    string sym_name = list_of_symbols_in_line.front();
    
    symbol_table.proccessGlobalSymbol(sym_name);

    list_of_symbols_in_line.pop_front();
  }
}

void process_extern_dir(){
  cout << "extern" << '\n';

  assert(list_of_symbols_in_line.size() > 0);

  while (list_of_symbols_in_line.size() > 0) {
    string sym_name = list_of_symbols_in_line.front();
    
    symbol_table.proccessExternSymbol(sym_name);

    list_of_symbols_in_line.pop_front();
  }
}

void end_previous_section() {
  if (curr_section_num != 0) {

  }
}

void process_section_dir(){
  assert(list_of_symbols_in_line.size() == 1);

  end_previous_section();

  string sec_name = list_of_symbols_in_line.front();
  list_of_symbols_in_line.pop_front();


  Section * new_sec = new Section(sec_name);
  sections.push_back(new_sec);
  curr_section_num++;
  location_counter = 0;

  symbol_table.putSection(sec_name);

}

bool processing_word_dir;
void proccess_symbol_in_word_dir() {
  static int n2 = 0;
  n2++;
  string sym_name = list_of_symbols_in_line.front();
  list_of_symbols_in_line.pop_front();


  symbol_table.proccessSymbolReference(sym_name, false, location_counter);

  char bytes[2];

  bytes[0] = 0;
  bytes[1] = 0;

  sections[curr_section_num]->write_bytes_at_the_end(bytes, 2);

  location_counter = location_counter + 2;
  cout << "WORD SYMBOL TEST CALLED " << n2 << ". TIME\n";
};
void proccess_literal_in_word_dir(int literal) {
  static int n = 0;
  n++;
  char bytes[2];

  bytes[0] = literal & 0xFF;
  bytes[1] = (literal >> 8) & 0xFF;

  sections[curr_section_num]->write_bytes_at_the_end(bytes, 2);

  location_counter = location_counter + 2;
  cout << "WORD LITERAL TEST CALLED " << n << ". TIME\n";
}
void process_word_dir(){
  cout << "word" << '\n';
  list_of_symbols_in_line.clear();

  processing_word_dir = false;
}

void process_skip_dir(int literal) {
  cout << "skip" << '\n';

  char t = 0;
  for (int i = 0; i < literal; i++) {
    sections[curr_section_num]->write_bytes_at_the_end(&t, 1);
    location_counter++;
  }

}

void process_end_dir(){
  cout << "end" << '\n';
  // TODO
  // zavrsi asembliranje napravi output
  symbol_table.printEverything();
  symbol_table.solveSymReferencesAndCreateRellocationRecords();

  for (Section * sec : sections) {
    sec->write_content_to_file();
    
  }
  for (Section * sec : sections) {
    sec->write_relocations_to_file();
    
  }

  outout_text_file.close();

  exit(0);
}


// B   nivo

void process_ascii_dir(char * str){
  
  assert(str[0] == '"');

  int i = 1;
  while(str[i] != '"' && str[i] != '\0') i++;

  assert(str[i] == '"');

  int num_of_chars = i - 1;

  assert(num_of_chars > 0);

  sections[curr_section_num]->write_bytes_at_the_end(str + 1, num_of_chars);
}


// C   nivo

void process_equ_dir(){

  cout << "equ" << '\n';
  list_of_symbols_in_line.clear();

}


