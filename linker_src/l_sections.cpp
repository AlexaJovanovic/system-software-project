#include "l_sections.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <fstream>

#include "l_symbols.h"

using namespace std;

OutputFileSections output_file_sections;
vector<relocation_record> curr_rela_section_records;
string section_name_for_curr_relocations;
section_name_and_content curr_section_being_read;
vector<section_name_and_content> sections_from_current_file;

bool OutputFileSections::section_exists(const string& sec_name) {
  for (int i = 0; i < this->section_names.size(); i++) {
    if (sec_name == section_names[i]) return true;
  }
  return false;
}

int OutputFileSections::get_section_size(const string& sec_name) {
  for (int i = 0; i < this->section_names.size(); i++) {
    if (section_names[i] == sec_name) return sections_contents[i].size();
  }
  return 0;
}

int OutputFileSections::get_section_index(const string& sec_name) {
  for (int i = 0; i < this->section_names.size(); i++) {
    if (this->section_names[i] == sec_name) return i;
  }
  return -1;
}

void OutputFileSections::put_section_if_does_not_exist(const string& sec_name) {
  if (!this->section_exists(sec_name)) {
    this->section_names.push_back(sec_name);
    this->sections_contents.push_back(vector<unsigned char>());
    this->section_reloc_records.push_back(vector<relocation_record>());
  }
}

void OutputFileSections::add_relocations_for_section(const string& sec_name,
  vector<relocation_record>& rel_records) {

  int sec_ind = this->get_section_index(sec_name);

  for (int i = 0; i < rel_records.size(); i++) {
    rel_records[i].offset += this->sections_contents[sec_ind].size();
  
    this->section_reloc_records[sec_ind].push_back(rel_records[i]);
  }

}

void OutputFileSections::add_content_to_sections(vector<section_name_and_content>& sectns_from_file) {
  for (int i = 0; i < sectns_from_file.size(); i++) {
    int sec_ind = this->get_section_index(sectns_from_file[i].name);
    if (sec_ind == -1) {
      cout << "Error while adding content to sections\n";
      exit(-1);
    }

    for (int j = 0; j < sectns_from_file[i].content.size(); j++) {
      this->sections_contents[sec_ind].push_back(sectns_from_file[i].content[j]);
    }
  }
}

void OutputFileSections::define_section_locations_in_global_sym_tab() {
  int location = 0;
  for(int i = 0; i < this->section_names.size(); i++) {
    cout << "defining section " << this->section_names[i] << " to value " << location << '\n';
    global_symbol_table.defineSectionValue(this->section_names[i], location);

    location += this->sections_contents[i].size();
  }
}



void OutputFileSections::resolve_relocations() {
  for (int i = 0; i < this->section_reloc_records.size(); i++) {
    cout << "RELOCATIONS FOR SEC " << this->section_names[i] << "\n";
    for (int j = 0; j < this->section_reloc_records[i].size(); j++) {
      int location = this->section_reloc_records[i][j].offset;
      int value = global_symbol_table.getSymbolValue(this->section_reloc_records[i][j].sym_name);
      int payload = 0;
      unsigned char bytes[2];
      if (this->section_reloc_records[i][j].is_pcrel) {
        int sec_addr = global_symbol_table.getSymbolValue(this->section_names[i]);
        payload = value - location - sec_addr + this->section_reloc_records[i][j].addend;
      }
      else {
        payload = value + this->section_reloc_records[i][j].addend;
      }
      bytes[0] = payload & 0xFF;
      bytes[1] = (payload >> 8) & 0xFF;

      cout << "Payload " << payload << " writen at " << location << '\n';

      this->sections_contents[i][location] = bytes[0];
      this->sections_contents[i][location + 1] = bytes[1];

    }
  }
}

extern ofstream output_file;

void OutputFileSections::write_to_file() {
  int file_offset = 0;

  cout << "started writing to a file\n";

  output_file << std::setbase(16);
  output_file << std::setfill('0');

  for (int i = 0; i < this->sections_contents.size(); i++) {
    for (int j = 0; j < this->sections_contents[i].size(); j++) {
      if ((file_offset) % 8 == 0) output_file << setw(4) << (short) file_offset << ": ";
      output_file << std::setw(2) << (unsigned) (unsigned char) this->sections_contents[i][j];
      file_offset++;
      if ((file_offset) % 8 == 0) output_file << "\n";
      else output_file << " ";
    }
  }
  while (file_offset % 8 != 0) {
    output_file << "00 ";
    file_offset++;
  }
  
}
