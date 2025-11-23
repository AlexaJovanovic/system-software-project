#include <stdio.h>
#include <iostream>
#include <cstring>
#include <fstream>

#include "section.h"
#include "symbols.h"

using namespace std;

char* output_file_name;
char* output_binary_name;
char* target_name;

ofstream outout_text_file;


#define DEFAULT_OUTPUT_NAME_LENGTH 13

#define DEFAULT_OUTPUT_NAME "asm_output.o"

#define DEFAULT_BINARY_NAME_LENGTH 13

#define DEFAULT_BINARY_NAME "asm_output.o"

int yyparse (void);
extern FILE * yyin;

void set_up_input_for_parsing() {
  FILE *myfile = fopen(target_name, "r");
  // make sure it's valid:
  if (!myfile) {
    cout << "I can't open a file!" << endl;
    exit(-1);
  }
  // set lex to read from it instead of defaulting to STDIN:
  yyin = myfile;
}

int main(int argc, char* argv[])
{ 
  if (argc!=2 && argc!=4) {
    cout << "ERROR: invalid arguments\n";
    return 0;
  }
  
  bool name_option_enabled = ! (strcmp("-o", argv[1]));

  if(name_option_enabled) {
    if (argc < 4) {
      cout << "ERROR: invalid arguments\n";
    }
    outout_text_file.open(argv[2]);
  }
  else {
    // no output file name was selected
    outout_text_file.open(DEFAULT_OUTPUT_NAME);
  }

  target_name = argv[argc-1];; 

  Section * undefined_sec = new Section("UNDEFINED");
  sections.push_back(undefined_sec);

  symbol_table.putSection("UNDEFINED");

  set_up_input_for_parsing();
  yyparse();

  outout_text_file.close();

  return 0;
}
