#include "section.h"
#include <vector>
#include <iostream>

int location_counter = 0;
int curr_section_num = 0;

std::vector<Section*> sections;

Section * curr_section = nullptr;

Section::Section(const std::string& sec_name) : name(sec_name) {

}

void Section::write_bytes_at_the_end(char* buffer, int n) {

  for (int i = 0; i < n; i++) {
    this->content.push_back(buffer[i]);
  }

}

void Section::write_bytes_at(int at, char* buffer, int n) {
  for (int i = 0; i < n; i++) {
    this->content[at + i] = buffer[i];
  }
}

void Section::add_relocation_record(int off, bool pc_rel, int sym, int addend) {
  relocation_record rel_rec;
  rel_rec.offset = off;
  rel_rec.is_pcrel = pc_rel;
  rel_rec.addend = addend;
  rel_rec.sym_no = sym;

  rel_records.push_back(rel_rec);
}

#include <fstream>
#include <iomanip>

using namespace std;

extern std::ofstream outout_text_file;

void Section::write_content_to_file() {
  if (this->name == "UNDEFINED") return;

  outout_text_file << "#." << this->name << '\n';
  outout_text_file << std::setbase(16);
  outout_text_file << std::setfill('0');
  int i = 0;
  while (i < content.size()) {
    outout_text_file << std::setw(2) << (unsigned) (unsigned char)content[i];
    
    if ((++i) % 8 == 0) outout_text_file << '\n';
    else outout_text_file << ' ';
  }
  if ((i) % 8 != 0) outout_text_file << '\n';
  outout_text_file << std::setfill(' ');
}

void Section::write_relocations_to_file() {
  if (this->rel_records.size() == 0) return;

  outout_text_file << "#.rela." << this->name << '\n';

  outout_text_file << "Offset  " << ' ';
  outout_text_file << setw(5) << "Type " << ' ';
  outout_text_file << setw(8) << "Symbol " << ' ';
  outout_text_file << "Addend" << '\n';


  outout_text_file << std::setbase(16);
  outout_text_file << std::setfill('0');

  for (relocation_record rel_rec : this->rel_records) {
    outout_text_file << setw(8) << setfill('0') << setbase(16) << rel_rec.offset << ' ';
    if (rel_rec.is_pcrel) outout_text_file << "PCREL ";
    else outout_text_file << "ABS   ";
    outout_text_file <<  std::setfill(' ') << setw(6) << rel_rec.sym_no << "   ";
    outout_text_file <<  std::setfill(' ') << setw(8) << rel_rec.addend << '\n';
  }
}

const int Section::get_curr_size() {
  return this->curr_size;
}