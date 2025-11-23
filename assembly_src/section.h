#ifndef SECTION_H
#define SECTION_H

#include <vector>
#include <string>

class Section;

extern int location_counter;
extern int curr_section_num;
extern Section * curr_section;

extern std::vector<Section*> sections;

struct relocation_record {
  int offset;
  bool is_pcrel;
  int sym_no;
  int addend;
};


class Section {
public:

  Section(const std::string& sec_name);

  const int get_curr_size();
  std::string get_name() {return name;};
  void write_bytes_at_the_end(char* buffer, int n);
  void write_bytes_at(int at, char* buffer, int n);
  void add_relocation_record(int off, bool pc_rel, int sym, int addend);

  void write_content_to_file();
  void write_relocations_to_file();
  
private:
  int curr_size = 0;
  
  std::vector<char> content;
  std::vector<relocation_record> rel_records;
  std::string name;
};

#endif