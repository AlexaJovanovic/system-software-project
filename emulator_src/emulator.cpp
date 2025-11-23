#include <iostream>
#include <fstream>
#include <string>
#include <bitset>
#include <iomanip>
using namespace std;

#define charLowMask 0b00001111
#define charHighMask 0b11110000
#define shortLowMask 0b0000000011111111
#define shortHighMask 0b1111111100000000

// AMs

#define AM_IMMED         0x00
#define AM_REGDIR        0x01
#define AM_REGDIR_OFF    0x05
#define AM_REGINDIR      0x02
#define AM_REGINDIR_OFF  0x03
#define AM_MEM           0x04

// Ups

#define UP_NONE     0x00
#define UP_PREDEC   0x01
#define UP_PREINC   0x02
#define UP_POSTDEC  0x03
#define UP_POSTINC  0x04

const unsigned MEM_SIZE = 1 << 16;

unsigned short memLoc;
unsigned regUpdate;

unsigned char memory[MEM_SIZE] = {0};
unsigned short r[8] = {0};
unsigned short psw = 0; // ... N C O Z
#define ZERO 1
#define OVERFLOW (1 << 1)
#define CARRY (1 << 2)
#define NEGATIVE (1 << 3)
#define INTE (1 << 15)





void loadMemContent(ifstream& file) {
    if (!file) {
      cout << "ERROR WHILE OPENING INPUT FILE\n";
      exit(-1);
    } 
    int i = 0;
    string line;
    while (getline(file, line)) {
        string adress = line.substr(0, 4);
        unsigned index;
        sscanf(adress.c_str(), "%x", &index);

        size_t pos = 6;
        for (int i = 0; i < 8; i++) {
            string hex = line.substr(pos, 2);
            unsigned num;
            sscanf(hex.c_str(), "%x", &num);
            memory[index] = (unsigned char)num;
            pos += 3;
            index++;
        }
    }


}

unsigned short offset(char low, char high) {
  unsigned short ret = (unsigned short)high << 8;
  ret |= low;
  return ret;
}

void halt() {
  r[7]++;
  cout << "\n\n\n\n\nEmulated processor executed halt instruction\nEmulated processor state:\npsw=0b";
  std::bitset<16> x(psw);
  cout << x << endl;

  for (int i = 0; i < 8; i++) {
    cout << 'r' << i << "=0x"; printf("%x ", r[i]);
  }

  cout << "\n\n";

  exit(0);
}


//push r[7], push psw, r[7]<=mem16[(reg[DDDD] mod 8)*2];
void software_interrupt() {
  unsigned regNum = memory[++r[7]] >> 4;
  r[7]++;
  memory[--r[6]] = r[7] >> 8;         // store higher byte
  memory[--r[6]] = r[7] & shortLowMask;  // store lower byte

  memory[--r[6]] = psw >> 8;         // store higher byte
  memory[--r[6]] = psw & shortLowMask;   // store lower byte

  memLoc = (r[regNum] % 8) * 2;
  r[7] = *(short *)& memory[memLoc]; // reading 2 bytes from memory
}

// pop psw, pop r[7];
void ret_software_interrupt() {
  psw = * (short *) &memory[r[6]];
  r[6] += 2;

  r[7] = * (short *) &memory[r[6]];
  r[6] += 2;
}

unsigned short immed() {
    r[7] += 2;
    unsigned short operand = 0;

    operand = *(short *) &memory[r[7]];
    r[7] += 2;
    //operand |= ((unsigned short)memory[r[7]++]) << 8;
    //operand |= ((unsigned short)memory[r[7]++]);
    return operand;
}

unsigned short regDir(unsigned regNum) {
  unsigned short operand = 0;
  operand = r[regNum];
  r[7] += 2;

  return operand;
}

unsigned short regDirOff(unsigned regNum) {
  r[7] += 2;
  r[7] += 2;
  
  unsigned short operand = 0;
  operand = r[regNum];

  operand += offset(memory[r[7]-2], memory[r[7] - 1]);

  return operand;
}

unsigned short regInd(unsigned regNum) {
  unsigned short operand = 0;
  memLoc = r[regNum];
  r[7]++;
  regUpdate = memory[r[7]++] >> 4;
  switch(regUpdate) {
  case UP_NONE: break;
  case UP_PREDEC: r[regNum] -= 2; memLoc -=2; break;
  case UP_PREINC: r[regNum] += 2; memLoc +=2; break;
  case UP_POSTDEC: r[regNum] -= 2; break;
  case UP_POSTINC: r[regNum] += 2; break;
  }
  operand = *(short*) &memory[memLoc];

  return operand;
}

unsigned short regIndOff(unsigned regNum) {
  unsigned short operand = 0;
  memLoc = r[regNum];
  r[7]++;
  regUpdate = memory[r[7]++] >> 4;
  switch(regUpdate) {
  case UP_NONE: break;
  case UP_PREDEC: r[regNum] -= 2; memLoc -=2; break;
  case UP_PREINC: r[regNum] += 2; memLoc +=2; break;
  case UP_POSTDEC: r[regNum] -= 2; break;
  case UP_POSTINC: r[regNum] += 2; break;
  }
  operand = *(short*) &memory[memLoc + offset(memory[r[7]], memory[r[7] + 1])];
  r[7] += 2;

  return operand;
}

unsigned short mem() {
  unsigned short operand = 0;
  r[7] += 2;
  memLoc = offset(memory[r[7]], memory[r[7] + 1]);
  operand = *(short*) &memory[memLoc];
  r[7] += 2;
  return operand;
}


void call_instr() {
  r[7]++;
  unsigned addrMode = memory[r[7] + 1] & charLowMask;

  unsigned short operand = 0;
  unsigned regNum = memory[r[7]] & charLowMask;

  switch(addrMode) {

  case AM_IMMED: 
    operand = immed();
    break;

  case AM_REGDIR:
    operand = regDir(regNum);    
    break;

  case AM_REGDIR_OFF:
    operand = regDirOff(regNum);
    break;

  case AM_REGINDIR:
    operand = regInd(regNum);
    break;

  case AM_REGINDIR_OFF:
    operand = regIndOff(regNum);
    break;

  case AM_MEM:
    operand = mem();
    break;
  }
  
  short temp = r[7] >> 8; 
  
  memory[--r[6]] = r[7] >> 8;         // store higher byty
  memory[--r[6]] = r[7] & shortLowMask;   // store lower byte

  r[7] = operand;
}

void ret_instr() {
  r[7] = *(short *) &memory[r[6]];
  r[6] += 2;
}

#define JMP 0
#define JEQ 1
#define JNE 2
#define JGT 3

void jump_instr() {
  unsigned char instr_modifier = memory[r[7]++] & charLowMask;

  unsigned addrMode = memory[r[7] + 1] & charLowMask;

  unsigned short operand = 0;
  unsigned regNum = memory[r[7]] & charLowMask;

  switch(addrMode) {

  case AM_IMMED: 
    operand = immed();
    break;

  case AM_REGDIR:
    operand = regDir(regNum);
    break;

  case AM_REGDIR_OFF:
    operand = regDirOff(regNum);
    break;

  case AM_REGINDIR:
    operand = regInd(regNum);
    break;

  case AM_REGINDIR_OFF:
    operand = regIndOff(regNum);
    break;

  case AM_MEM:
    operand = mem();
    break;
  }

  switch(instr_modifier) {
    case JMP: r[7] = operand; break;
    case JEQ: if (psw & ZERO) r[7] = operand; break;
    case JNE: if (psw & ZERO == 0) r[7] = operand; break;
    case JGT: if (psw & ZERO == 0 && psw & OVERFLOW == psw & NEGATIVE) r[7] = operand; break;
  }

}

void swap_instr() {
  r[7]++;
  unsigned srcReg = memory[r[7]] & charLowMask;
  unsigned dstReg = memory[r[7]] >> 4;
  r[7]++;

  unsigned short temp = r[srcReg];
  r[srcReg] = r[dstReg];
  r[dstReg] = temp;
}


#define ADD 0
#define SUB 1
#define MUL 2
#define DIV 3
#define CMP 4

void arithmetic_instr() {
  unsigned char instr_modifier = memory[r[7]++] & charLowMask;

  unsigned srcReg = memory[r[7]] & charLowMask;
  unsigned dstReg = (memory[r[7]] >> 4) & charLowMask;

  r[7]++;

  switch(instr_modifier) {
    case ADD: r[dstReg] += r[srcReg]; break;
    case SUB: r[dstReg] -= r[srcReg]; break;
    case MUL: r[dstReg] *= r[srcReg]; break;
    case DIV: r[dstReg] /= r[srcReg]; break;
    case CMP:  
      short temp = r[dstReg] - r[srcReg];

      if (temp == 0) psw |= ZERO; else psw &= ~ZERO;
      if (temp < 0) psw |= NEGATIVE; else psw &= ~NEGATIVE;
      if ((short)r[dstReg] >= 0 && temp < 0) psw |= CARRY; else psw &= ~CARRY;
      if ((short)r[dstReg] < 0 && temp >= 0) psw |= OVERFLOW; else psw &= ~OVERFLOW; 
      
      break;
  }

}

#define NOT 0
#define AND 1
#define OR 2
#define XOR 3
#define TEST 4

void logical_instr() {
  unsigned char instr_modifier = memory[r[7]] & charLowMask;
  r[7]++;

  unsigned srcReg = memory[r[7]] & charLowMask;
  unsigned dstReg = memory[r[7]] >> 4;
  r[7]++;

  switch(instr_modifier) {
    case NOT: r[dstReg] = ~r[dstReg]; break;
    case AND: r[dstReg] &= r[srcReg]; break;
    case OR: r[dstReg] |= r[srcReg]; break;
    case XOR: r[dstReg] ^= r[srcReg]; break;
    case TEST:  
      short temp = r[dstReg] & r[srcReg];
      if (temp == 0) psw |= ZERO; else psw &= ~ZERO;
      if (temp < 0) psw |= NEGATIVE; else psw &= ~NEGATIVE;
      break;
  }

}

#define SHL 0
#define SHR 1

void shift_instr() {
  unsigned char instr_modifier = memory[r[7]] & charLowMask;
  r[7]++;

  unsigned srcReg = memory[r[7]] & charLowMask;
  unsigned dstReg = memory[r[7]] >> 4;
  r[7]++;

  switch(instr_modifier) {
  case SHL: 
    if ((r[dstReg] >> (16 - r[srcReg])) & 1) psw |= CARRY; else psw &= ~CARRY;
    r[dstReg] <<= r[srcReg];
    if ((short) r[dstReg] < 0) psw |= NEGATIVE; else psw &= ~NEGATIVE;
    if (r[dstReg] == 0) psw |= ZERO; else psw &= ~ZERO;
    break;
  case SHR:
    if ((r[dstReg] >> (r[srcReg]-1)) & 1) psw |= CARRY; else psw &= ~CARRY;
    r[dstReg] = ((short)r[dstReg]) >> r[srcReg];
    if ((short)r[dstReg] < 0) psw |= NEGATIVE; else psw &= ~NEGATIVE;
    if (r[dstReg] == 0) psw |= ZERO; else psw &= ~ZERO;
  
    break;
  }
}

void load_instr() {
  r[7]++;
  unsigned addrMode = memory[r[7] + 1] & charLowMask;

  unsigned short operand = 0;
  unsigned srcReg = memory[r[7]] & charLowMask;
  unsigned dstReg = memory[r[7]] >> 4; 

  switch(addrMode) {

  case AM_IMMED: 
    operand = immed();
    break;

  case AM_REGDIR:
    operand = regDir(srcReg);
    break;

  case AM_REGDIR_OFF:
    operand = regDirOff(srcReg);
    break;

  case AM_REGINDIR:
    operand = regInd(srcReg);
    break;

  case AM_REGINDIR_OFF:
    operand = regIndOff(srcReg);
    break;

  case AM_MEM:
    operand = mem();
    break;
  }


  r[dstReg] = operand;
}

void store_instr() {
  r[7]++;
  unsigned addrMode = memory[r[7] + 1] & charLowMask;


  unsigned srcReg = memory[r[7]] & charLowMask;
  unsigned dstReg = memory[r[7]] >> 4; 

  switch(addrMode) {

  case AM_IMMED: 
    cout << "Store + Immed!\n";
    exit(-1);

  case AM_REGDIR:
    r[srcReg] = r[dstReg];
    r[7] += 2;
    break;

  case AM_REGDIR_OFF:
    cout << "Store + RegDirOff!\n";
    exit(-1);

  case AM_REGINDIR:
    memLoc = r[srcReg];
    r[7]++;
    regUpdate = memory[r[7]++] >> 4;
    switch(regUpdate) {
    case UP_NONE: break;
    case UP_PREDEC: r[srcReg] -= 2; memLoc -=2; break;
    case UP_PREINC: r[srcReg] += 2; memLoc +=2; break;
    case UP_POSTDEC: r[srcReg] -= 2; break;
    case UP_POSTINC: r[srcReg] += 2; break;
    }
    
    *(short*) &memory[memLoc] = r[dstReg];
    
    break;

  case AM_REGINDIR_OFF:
    memLoc = r[srcReg];
    r[7]++;
    regUpdate = memory[r[7]++] >> 4;
    switch(regUpdate) {
    case UP_NONE: break;
    case UP_PREDEC: r[srcReg] -= 2; memLoc -=2; break;
    case UP_PREINC: r[srcReg] += 2; memLoc +=2; break;
    case UP_POSTDEC: r[srcReg] -= 2; break;
    case UP_POSTINC: r[srcReg] += 2; break;
    }
    memLoc += offset(memory[r[7]], memory[r[7] + 1]);
    *(short*) &memory[memLoc] = r[dstReg];
    r[7] += 2;
    break;

  case AM_MEM:
    r[7] += 2;
    memLoc = offset(memory[r[7]], memory[r[7] + 1]);
    *(short*) &memory[memLoc] = r[dstReg];
    r[7] += 2;
    break;
  }
}

#include <iomanip>

int main(int argc, char** argv) {

    if (argc < 2) {
        cout << "Invalid number of arguments!\n";
        exit(-1);
    }
    ifstream input_file(argv[1]);
    loadMemContent(input_file);

    r[7] = *(short*) &memory[0];
    while (r[7] < MEM_SIZE) {
      switch(memory[r[7]] >> 4) {
      case 0: halt(); break;  // done
      case 1: software_interrupt(); break;  // done
      case 2: ret_software_interrupt(); break;  // done
      case 3: call_instr(); break;
      case 4: ret_instr(); break; // done
      case 5: jump_instr(); break;
      case 6: swap_instr(); break;   // done
      case 7: arithmetic_instr(); break; // done
      case 8: logical_instr(); break; // done
      case 9: shift_instr(); break; // done
      case 10: load_instr(); break;
      case 11: store_instr(); break;
      default: cout << "Invalid operation code!\n";
        break;
      }
      if (r[7] == 0) break;
    }

    /*Emulated processor executed halt instruction
    Emulated processor state:
    psw=0b0000000000000000
    r0=0x0000 r1=0x0000 r2=0x0000 r3=0x0000
    r4=0x0000 r5=0x0000 r6=0x0000
    r7=0x0000*/

  return 0;

}