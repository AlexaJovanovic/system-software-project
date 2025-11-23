#ifndef L_SECTIONS_H
#define L_SECTIONS_H

#include <vector>
#include <string>

using namespace std;

class OutputFileSections;
struct relocation_record;
struct section_name_and_content;

extern OutputFileSections output_file_sections;
extern vector<relocation_record> curr_rela_section_records;
extern string section_name_for_curr_relocations;
extern section_name_and_content curr_section_being_read;
extern vector<section_name_and_content> sections_from_current_file;

struct relocation_record {
  int offset;
  bool is_pcrel;
  int sym_no;
  string sym_name;
  int addend;
};

struct section_name_and_content {
  string name;
  vector<char> content;
};

class OutputFileSections {
public:

  bool section_exists(const string& sec_name);

  int get_section_size(const string& sec_name);

  int get_section_index(const string& sec_name);

  void put_section_if_does_not_exist(const string& sec_name);

  void add_relocations_for_section(const string& sec_name, vector<relocation_record>& rel_records);

  void add_content_to_sections(vector<section_name_and_content>& sectns_from_file);

  void define_section_locations_in_global_sym_tab();

  void resolve_relocations();

  void write_to_file();

private:
  vector<string> section_names;
  vector<vector<unsigned char>> sections_contents;
  vector<vector<relocation_record>> section_reloc_records;
};



#endif