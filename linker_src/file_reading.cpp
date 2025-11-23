#include "file_reading.h"

#include <iostream>

#include "l_symbols.h"
#include "l_sections.h"

using namespace std;

bool section_is_being_read;

void proccess_hex_number(int val) {
  if (section_is_being_read) curr_section_being_read.content.push_back((unsigned char) val);
}

void proccess_symbol_table_header() {
  cout << "SYM TABLE HEADER READ\n";
}

void proccess_undefined_symbol_entry() {
  sym_record rec(0, 0, true, true, 0, "UNDEFINED");

  cout << "UNDEFINED READ\n";

  curr_file_symbols.push_back(rec);
}
void proccess_sctn_symbol_entry(int num, int value, int section, char * name) {
  sym_record rec(num, value, true, true, section, string(name));
  free(name);
  cout << "SECTION ENTRY READ\n";
  curr_file_symbols.push_back(rec);
}
void proccess_local_symbol_entry(int num, int value, int section, char * name) {
  sym_record rec(num, value, false, true, section, string(name));
  free(name);

  curr_file_symbols.push_back(rec);
}
void proccess_global_symbol_entry(int num, int value, int section, char * name) {
  sym_record rec(num, value, false, false, section, string(name));
  free(name);

  cout << "GLOBAL SYM ENTRY READ\n";
  curr_file_symbols.push_back(rec);
}

void finish_reading_sym_table() {
  for(int i = 0; i < curr_file_symbols.size(); i++){
    curr_file_symbols[i].section_name = curr_file_symbols[curr_file_symbols[i].section].name;
  }

  for (int i = 1; i < curr_file_symbols.size(); i++) {
    if (curr_file_symbols[i].is_local) continue;    // local
    if (curr_file_symbols[i].section == 0) continue; // undefined

    curr_file_symbols[i].value += output_file_sections.get_section_size(curr_file_symbols[i].section_name);
  }
  
  for (int i = 1; i < curr_file_symbols.size(); i++) {
    if ((!curr_file_symbols[i].is_section) && curr_file_symbols[i].is_local) continue;    // local
    global_symbol_table.putSymbol(curr_file_symbols[i]);
  }

  for(sym_record sym_rec: curr_file_symbols){
    cout << sym_rec.no << '\t';
    cout << sym_rec.value << '\t';
    cout << sym_rec.is_section << '\t';
    cout << sym_rec.is_local << '\t';
    cout << sym_rec.section << '\t';
    cout << sym_rec.section_name << ' ';
    cout << sym_rec.name << '\n';
  }
  cout << '\n';
}

void proccess_section_header(char * sec_name) {
  string section_name = string(sec_name);
  output_file_sections.put_section_if_does_not_exist(section_name);

  curr_section_being_read.name = section_name;
  curr_section_being_read.content.clear();

  section_is_being_read = true;

  free(sec_name);
}
void finish_reading_section() {
  section_is_being_read = false;
  sections_from_current_file.push_back(curr_section_being_read);

  curr_section_being_read.content.clear();
}


void proccess_rela_section_header(char * sec_name) {
  section_name_for_curr_relocations = string(sec_name);

  free(sec_name);
}

void proccess_abs_rela_table_entry(int offset, int sym_no, int addend) {
  relocation_record rel_rec;
  rel_rec.offset = offset;
  rel_rec.is_pcrel = false;
  rel_rec.sym_no = sym_no;
  rel_rec.addend = addend;

  curr_rela_section_records.push_back(rel_rec);
}
void proccess_pcrel_rela_table_entry(int offset, int sym_no, int addend) {
  relocation_record rel_rec;
  rel_rec.offset = offset;
  rel_rec.is_pcrel = true;
  rel_rec.sym_no = sym_no;
  rel_rec.addend = addend;

  curr_rela_section_records.push_back(rel_rec);
}

void finish_reading_rela_section() {

  // update rel record fields

  for (int i = 0; i < curr_rela_section_records.size(); i++) {
    curr_rela_section_records[i].sym_name = curr_file_symbols[curr_rela_section_records[i].sym_no].name;
    
    int rel_sym_no = curr_rela_section_records[i].sym_no;
    if (curr_file_symbols[rel_sym_no].is_section) {
      curr_rela_section_records[i].addend += curr_file_symbols[curr_rela_section_records[i].sym_no].value;
    }
  }

  for(relocation_record rel_rec: curr_rela_section_records){
    cout << rel_rec.offset << '\t';
    cout << rel_rec.is_pcrel << '\t';
    cout << rel_rec.sym_no << '\t';
    cout << rel_rec.sym_name << '\t';
    cout << rel_rec.addend << '\n';
  }
  cout << '\n';

  output_file_sections.add_relocations_for_section(section_name_for_curr_relocations, curr_rela_section_records);
  curr_rela_section_records.clear();
}