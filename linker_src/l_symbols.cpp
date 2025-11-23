#include "l_symbols.h"

#include <assert.h>
#include <iostream>
#include <string>
#include <cstring>
#include <list>

#include "l_sections.h"

using namespace std;

vector<sym_record> curr_file_symbols;
SymbolTable global_symbol_table;

void end_of_input_file() {
  output_file_sections.add_content_to_sections(sections_from_current_file);
  sections_from_current_file.clear();

  curr_file_symbols.clear();
}

void end_of_all_input_files() {
  cout << "END OF ALL FILES\n";

  global_symbol_table.checkIfAllSymbolsAreDefined();

  output_file_sections.define_section_locations_in_global_sym_tab();

  global_symbol_table.defineGlobalSymbolValuesBasedOnSectionValues();

  output_file_sections.resolve_relocations();

  output_file_sections.write_to_file();
}

sym_record::sym_record(int sym_no, int sym_value, bool section, bool local, int sym_section, const string& sym_name)
  : no(sym_no), value(sym_value), is_section(section), is_local(local), section(sym_section), name(sym_name) {
  
}

int SymbolTable::getSymbolNo(const string &sym_name) {
  for (int i = 0; i < symbol_records.size(); i++) {
    if (this->symbol_records[i].name == sym_name) return i;
  }
  return -1;
}

int SymbolTable::getSymbolValue(const string &sym_name) {
  int ind = this->getSymbolNo(sym_name);
  return this->symbol_records[ind].value;
}

void SymbolTable::defineSectionValue(const string& sec_name, int val) {
  int ind = this->getSymbolNo(sec_name);
  assert(ind != -1);
  assert(this->symbol_records[ind].is_section);

  this->symbol_records[ind].value = val;
}

void SymbolTable::putSymbol(sym_record& sym_rec) {
  int ind = this->getSymbolNo(sym_rec.name);
  
  if (ind == -1) {
    this->symbol_records.push_back(sym_rec);
  }
  else {
    // symbol already exists in the table

    if (!sym_rec.is_section) {
      bool sym_defined = sym_rec.section > 0;
      if (sym_defined) {
        if (this->symbol_records[ind].section > 0) {
          // symbol is already defined in the table 
          cout << "ERROR Symbol: " << symbol_records[ind].name << " has multiple definitions\n";
          exit(-1);
        }
        else {
          // if symbol int the table is not defined
          // define it 
          this->symbol_records[ind].value = sym_rec.value;
          this->symbol_records[ind].section = 1;
          this->symbol_records[ind].section_name = sym_rec.section_name;
        }
      }
    }
  }

}

#include <fstream>
#include <iomanip>

void SymbolTable::checkIfAllSymbolsAreDefined() {
  for (int i = 0; i < this->symbol_records.size(); i++) {
    if (this->symbol_records[i].section == 0) {
      cout << "ERROR Symbol: " << this->symbol_records[i].name;
      cout << " is not defined\n";
      exit(-2);
    }
    else {
      cout << "Symbol: " << this->symbol_records[i].name << " in sec " << this->symbol_records[i].section_name <<" defined\n";
    }
  }
}

void SymbolTable::defineGlobalSymbolValuesBasedOnSectionValues() {
  for (int i = 0; i < this->symbol_records.size(); i++) {
    if (!this->symbol_records[i].is_section) {
      int scn_ind = this->getSymbolNo(this->symbol_records[i].section_name);
      assert(scn_ind != -1);
      this->symbol_records[i].value += this->symbol_records[scn_ind].value;
    }
  }
  for (int i = 0; i < this->symbol_records.size(); i++) {
    cout << "sym " << this->symbol_records[i].name << " val:" << this->symbol_records[i].value << "\n";
  }
}

int SymbolTable::putSymbolIfNewAndGetNo(const string& sym_name) {
  return 0;
}

SymbolTable::SymbolTable() {
  this->n = 0;
}


