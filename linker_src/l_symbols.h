#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <string>
#include <list>
#include <vector>

using namespace std;

class SymbolTable;
struct sym_record;

extern SymbolTable symbol_table;

extern vector<sym_record> curr_file_symbols;

extern SymbolTable global_symbol_table;

void end_of_input_file();
void end_of_all_input_files();

struct sym_record {
  sym_record(int sym_no, int sym_value, bool section, bool local, int sym_section, const string& sym_name);

  int no;
  int value;
  bool is_section = false;
  bool is_local = true;
  int section = 0;
  string section_name;
  string name;
};

class SymbolTable {
public:

  SymbolTable();

  int getSymbolNo(const string &sym_name);

  int getSymbolValue(const string &sym_name);

  void defineSectionValue(const string& sec_name, int val);

  void putSymbol(sym_record& sym_rec);
  
  void printEverything();

  void checkIfAllSymbolsAreDefined();

  void defineGlobalSymbolValuesBasedOnSectionValues();

private:
  int n;

  int putSymbolIfNewAndGetNo(const string& sym_name);

  vector<sym_record> symbol_records;
};

#endif