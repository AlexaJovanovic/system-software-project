#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <string>
#include <list>
#include <vector>

using namespace std;

class SymbolTable;

extern SymbolTable symbol_table;

extern list<string> list_of_symbols_in_line;

void register_symbol(char* sym);

void register_label(char* label);

struct sym_record {
  sym_record(const string& sym_name);

  string name;
  int section_id = 0;
  int offset = -1;
  bool is_local = true;
  bool is_extern = false;
  bool is_section = false;
  int id;
};

struct sym_reference {
  int section_num;
  int offset;
  bool is_pcrel;
};

class SymbolTable {
public:

  SymbolTable();

  int getSymbolNo(const string &sym_name);

  void putSection(const string& sec_name);

  void proccessGlobalSymbol(const string& sym_name);

  void proccessExternSymbol(const string& sym_name);

  void proccessSymbolReference(const string& sym_name, bool is_pcrel_ref, int ref_off);
  
  void defineSymbol(const string& sym_name);

  void printEverything();

  void solveSymReferencesAndCreateRellocationRecords();

private:
  int n;

  int putSymbolIfNewAndGetNo(const string& sym_name);

  vector<sym_record> symbol_records;
  vector<vector<sym_reference>> symbol_references;
};

#endif