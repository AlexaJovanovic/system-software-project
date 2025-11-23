#include <stdio.h>
#include <iostream>
#include <cstring>
#include <fstream>

#include "l_symbols.h"

using namespace std;

char* output_file_name;
char* output_binary_name;
char* target_name;

ofstream output_file;

#define DEFAULT_OUTPUT_NAME "ln_output.hex"

int yyparse (void);
extern FILE * yyin;

void set_up_file_for_parsing(char * file_name) {
  FILE *myfile = fopen(file_name, "r");
  // make sure it's valid:
  if (!myfile) {
    cout << "ERROR: can't open a file!" << endl;
    exit(-1);
  }
  // set lex to read from it instead of defaulting to STDIN:
  yyin = myfile;
}

int main(int argc, char* argv[])
{ 
  if (argc < 2) {
    cout << "ERROR: invalid arguments\n";
    return -10;
  }
  
  int i = 1;
  bool hex_option_detected = false;
  bool name_option_detected = false;

  if (!(strcmp("-hex", argv[1]))) {
    hex_option_detected = true;
    if (argc < 3) {
      cout << "ERROR: invalid arguments\n";
      return -10;
    }
    if (!(strcmp("-o", argv[2]))) {
      if (argc < 5) {
        cout << "ERROR: invalid arguments\n";
        return -10;
      }
      else {
        name_option_detected = true;
        output_file.open(argv[3]);
        i = 4;
      }
    }
    else {
      i = 2;
    }
  }
  if (!(strcmp("-o", argv[1]))) {
    name_option_detected = true;
    if (argc < 4) {
      cout << "ERROR: invalid arguments\n";
      return -10;
    }
    if (!(strcmp("-hex", argv[3]))) {
      hex_option_detected = true;
      if (argc < 5) {
        cout << "ERROR: invalid arguments\n";
        return -10;
      }
      
      output_file.open(argv[2]);
      i = 4;
      
    }
  }

  if (!hex_option_detected) return 0;
  if (!name_option_detected) output_file.open(DEFAULT_OUTPUT_NAME);

  cout << "targets: ";
  for (int j = i; j < argc; j++) {
    cout << argv[j] << ' ';
  }
  cout << "\n";
  
  while (i < argc) {
    set_up_file_for_parsing(argv[i]);
    yyparse();

    end_of_input_file();

    i++;
  }
  end_of_all_input_files();
  
  output_file.close();

  return 0;
}