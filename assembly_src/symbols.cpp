#include "symbols.h"

#include <iostream>
#include <string>
#include <cstring>
#include <list>

#include "section.h"

using namespace std;

list<string> list_of_symbols_in_line;

SymbolTable symbol_table;

void register_symbol(char* sym) {
  cout << "Sym: " << sym << '\n';
  
  list_of_symbols_in_line.push_back(string(sym));
}

void register_label(char* label) {
  cout << label << '\n';

  symbol_table.defineSymbol(string(label, strlen(label) - 1));
}

sym_record::sym_record(const string& sym_name) : name(sym_name) {

}

int SymbolTable::getSymbolNo(const string &sym_name) {
  for (int i = 0; i < symbol_records.size(); i++) {
    if (this->symbol_records[i].name == sym_name) return i;
  }
  return -1;
}

void SymbolTable::putSection(const string& sec_name) {
  int sym_no = this->putSymbolIfNewAndGetNo(sec_name);

  symbol_records[sym_no].is_section = true;
  symbol_records[sym_no].section_id = curr_section_num;
  symbol_records[sym_no].offset = location_counter;
}

void SymbolTable::proccessGlobalSymbol(const string& sym_name) {
  int sym_no = this->putSymbolIfNewAndGetNo(sym_name);

  symbol_records[sym_no].is_local = false;
}

void SymbolTable::proccessExternSymbol(const string& sym_name) {
  int sym_no = this->putSymbolIfNewAndGetNo(sym_name);

  symbol_records[sym_no].is_extern = true;
  symbol_records[sym_no].is_local = false;
}

void SymbolTable::proccessSymbolReference(const string& sym_name, bool is_pcrel_ref, int ref_off) {
  int sym_no = this->putSymbolIfNewAndGetNo(sym_name);

  sym_reference sym_ref;
  sym_ref.is_pcrel = is_pcrel_ref;
  sym_ref.section_num = curr_section_num;
  sym_ref.offset = ref_off;

  symbol_references[sym_no].push_back(sym_ref);
}
void SymbolTable::defineSymbol(const string& sym_name) {
  int sym_no = this->putSymbolIfNewAndGetNo(sym_name);

  symbol_records[sym_no].section_id = curr_section_num;
  symbol_records[sym_no].offset = location_counter;
}

#include <fstream>
#include <iomanip>
extern ofstream outout_text_file;

void SymbolTable::printEverything() {
  outout_text_file << "#.symtab\n";
  
  outout_text_file << setw(4) << "Num" << ' ';
  outout_text_file << setw(8) << "Value   " << ' ';
  outout_text_file << setw(5) << "Type " << ' ';
  outout_text_file << setw(4) << "Bind" << ' ';
  outout_text_file << setw(3) << "Ndx" << ' ';
  outout_text_file << "Name" << '\n';
  
  int i = 0;
  for (sym_record rec : this->symbol_records) {
    outout_text_file << setw(3) << i++ << ": ";
    outout_text_file << setw(8) << setfill('0') << setbase(16) << rec.offset << ' ';
    outout_text_file << setfill(' ');
    if (rec.is_section) outout_text_file << "SCTN  ";
    else outout_text_file << "NOTYP ";
    if(rec.is_local) outout_text_file << "LOC  ";
    else outout_text_file << "GLOB ";
    int sec_no = getSymbolNo(sections[rec.section_id]->get_name());
    outout_text_file << setw(3) << sec_no << ' ';
    outout_text_file << rec.name << '\n';
  }
}

void SymbolTable::solveSymReferencesAndCreateRellocationRecords() {
  for (int i = 0; i < symbol_references.size(); i++) {
    for(sym_reference ref : symbol_references[i]) {
      if (symbol_records[i].is_section) continue;;
      
      int addend = 0;
      int ref_section_sym_no = putSymbolIfNewAndGetNo(sections[this->symbol_records[i].section_id]->get_name());
      if (ref.is_pcrel) {
        addend = addend - 2;
      }
      if (symbol_records[i].is_extern) {
        sections[ref.section_num]->add_relocation_record(ref.offset, ref.is_pcrel, i, addend);
      }
      else {
        if (symbol_records[i].offset == -1) {
          cout << "ERROR Undefined symbol\n";
          exit(-1);
        }
        if (ref.is_pcrel && (ref.section_num == symbol_records[i].section_id)) {
          int value = symbol_records[i].offset - (ref.offset + 2);
          char bytes[2];

          bytes[0] = value & 0xFF;
          bytes[1] = (value >> 8) & 0xFF;

          sections[ref.section_num]->write_bytes_at(ref.offset, bytes , 2);
        }
        else {
          if (symbol_records[i].is_local) {
            addend = symbol_records[i].offset;
            sections[ref.section_num]->add_relocation_record(ref.offset, ref.is_pcrel, ref_section_sym_no, addend);
          }
          else {
            sections[ref.section_num]->add_relocation_record(ref.offset, ref.is_pcrel, i, addend);
          }
        }
      }
    }
  }
}

int SymbolTable::putSymbolIfNewAndGetNo(const string& sym_name) {
  int sym_no = this->getSymbolNo(sym_name);

  bool symbol_does_not_exists = sym_no < 0;

  if (symbol_does_not_exists) {
    sym_record sym_rec(sym_name);
    this->symbol_records.push_back(sym_rec);
    this->symbol_references.push_back(vector<sym_reference>());
    
    sym_no = this->symbol_records.size() - 1;
  }
  
  return sym_no;
}

SymbolTable::SymbolTable() {
  this->n = 0;
}


