/*
    REFER TO THE SUBMISSION INSTRUCTION FOR DETAILS

    Name 1: Tamim Hasan
    UTEID 2: th34492
*/

/***************************************************************/
/*                                                             */
/*   LC-3b Instruction Level Simulator                         */
/*                                                             */
/*   EE 460N                                                   */
/*   The University of Texas at Austin                         */
/*                                                             */
/***************************************************************/

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/***************************************************************/
/*                                                             */
/* Files: isaprogram   LC-3b machine language program file     */
/*                                                             */
/***************************************************************/

/***************************************************************/
/* These are the functions you'll have to write.               */
/***************************************************************/

void process_instruction();

/***************************************************************/
/* A couple of useful definitions.                             */
/***************************************************************/
#define FALSE 0
#define TRUE  1

/***************************************************************/
/* Use this to avoid overflowing 16 bits on the bus.           */
/***************************************************************/
#define Low16bits(x) ((x) & 0xFFFF)

/***************************************************************/
/* Main memory.                                                */
/***************************************************************/
/* MEMORY[A][0] stores the least significant byte of word at word address A
   MEMORY[A][1] stores the most significant byte of word at word address A 
*/

#define WORDS_IN_MEM    0x08000 
int MEMORY[WORDS_IN_MEM][2];

/***************************************************************/

/***************************************************************/

/***************************************************************/
/* LC-3b State info.                                           */
/***************************************************************/
#define LC_3b_REGS 8

int RUN_BIT;	/* run bit */


typedef struct System_Latches_Struct{

  int PC,		/* program counter */
    N,		/* n condition bit */
    Z,		/* z condition bit */
    P;		/* p condition bit */
  int REGS[LC_3b_REGS]; /* register file. */
} System_Latches;

/* Data Structure for Latch */

System_Latches CURRENT_LATCHES, NEXT_LATCHES;

/***************************************************************/
/* A cycle counter.                                            */
/***************************************************************/
int INSTRUCTION_COUNT;

/***************************************************************/
/*                                                             */
/* Procedure : help                                            */
/*                                                             */
/* Purpose   : Print out a list of commands                    */
/*                                                             */
/***************************************************************/
void help() {                                                    
  printf("----------------LC-3b ISIM Help-----------------------\n");
  printf("go               -  run program to completion         \n");
  printf("run n            -  execute program for n instructions\n");
  printf("mdump low high   -  dump memory from low to high      \n");
  printf("rdump            -  dump the register & bus values    \n");
  printf("?                -  display this help menu            \n");
  printf("quit             -  exit the program                  \n\n");
}

/***************************************************************/
/*                                                             */
/* Procedure : cycle                                           */
/*                                                             */
/* Purpose   : Execute a cycle                                 */
/*                                                             */
/***************************************************************/
void cycle() {                                                

  process_instruction();
  CURRENT_LATCHES = NEXT_LATCHES;
  INSTRUCTION_COUNT++;
}

/***************************************************************/
/*                                                             */
/* Procedure : run n                                           */
/*                                                             */
/* Purpose   : Simulate the LC-3b for n cycles                 */
/*                                                             */
/***************************************************************/
void run(int num_cycles) {                                      
  int i;

  if (RUN_BIT == FALSE) {
    printf("Can't simulate, Simulator is halted\n\n");
    return;
  }

  printf("Simulating for %d cycles...\n\n", num_cycles);
  for (i = 0; i < num_cycles; i++) {
    if (CURRENT_LATCHES.PC == 0x0000) {
	    RUN_BIT = FALSE;
	    printf("Simulator halted\n\n");
	    break;
    }
    cycle();
  }
}

/***************************************************************/
/*                                                             */
/* Procedure : go                                              */
/*                                                             */
/* Purpose   : Simulate the LC-3b until HALTed                 */
/*                                                             */
/***************************************************************/
void go() {                                                     
  if (RUN_BIT == FALSE) {
    printf("Can't simulate, Simulator is halted\n\n");
    return;
  }

  printf("Simulating...\n\n");
  while (CURRENT_LATCHES.PC != 0x0000)
    cycle();
  RUN_BIT = FALSE;
  printf("Simulator halted\n\n");
}

/***************************************************************/ 
/*                                                             */
/* Procedure : mdump                                           */
/*                                                             */
/* Purpose   : Dump a word-aligned region of memory to the     */
/*             output file.                                    */
/*                                                             */
/***************************************************************/
void mdump(FILE * dumpsim_file, int start, int stop) {          
  int address; /* this is a byte address */

  printf("\nMemory content [0x%.4x..0x%.4x] :\n", start, stop);
  printf("-------------------------------------\n");
  for (address = (start >> 1); address <= (stop >> 1); address++)
    printf("  0x%.4x (%d) : 0x%.2x%.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
  printf("\n");

  /* dump the memory contents into the dumpsim file */
  fprintf(dumpsim_file, "\nMemory content [0x%.4x..0x%.4x] :\n", start, stop);
  fprintf(dumpsim_file, "-------------------------------------\n");
  for (address = (start >> 1); address <= (stop >> 1); address++)
    fprintf(dumpsim_file, " 0x%.4x (%d) : 0x%.2x%.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
  fprintf(dumpsim_file, "\n");
  fflush(dumpsim_file);
}

/***************************************************************/
/*                                                             */
/* Procedure : rdump                                           */
/*                                                             */
/* Purpose   : Dump current register and bus values to the     */   
/*             output file.                                    */
/*                                                             */
/***************************************************************/
void rdump(FILE * dumpsim_file) {                               
  int k; 

  printf("\nCurrent register/bus values :\n");
  printf("-------------------------------------\n");
  printf("Instruction Count : %d\n", INSTRUCTION_COUNT);
  printf("PC                : 0x%.4x\n", CURRENT_LATCHES.PC);
  printf("CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
  printf("Registers:\n");
  for (k = 0; k < LC_3b_REGS; k++)
    printf("%d: 0x%.4x\n", k, CURRENT_LATCHES.REGS[k]);
  printf("\n");

  /* dump the state information into the dumpsim file */
  fprintf(dumpsim_file, "\nCurrent register/bus values :\n");
  fprintf(dumpsim_file, "-------------------------------------\n");
  fprintf(dumpsim_file, "Instruction Count : %d\n", INSTRUCTION_COUNT);
  fprintf(dumpsim_file, "PC                : 0x%.4x\n", CURRENT_LATCHES.PC);
  fprintf(dumpsim_file, "CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
  fprintf(dumpsim_file, "Registers:\n");
  for (k = 0; k < LC_3b_REGS; k++)
    fprintf(dumpsim_file, "%d: 0x%.4x\n", k, CURRENT_LATCHES.REGS[k]);
  fprintf(dumpsim_file, "\n");
  fflush(dumpsim_file);
}

/***************************************************************/
/*                                                             */
/* Procedure : get_command                                     */
/*                                                             */
/* Purpose   : Read a command from standard input.             */  
/*                                                             */
/***************************************************************/
void get_command(FILE * dumpsim_file) {                         
  char buffer[20];
  int start, stop, cycles;

  printf("LC-3b-SIM> ");

  scanf("%s", buffer);
  printf("\n");

  switch(buffer[0]) {
  case 'G':
  case 'g':
    go();
    break;

  case 'M':
  case 'm':
    scanf("%i %i", &start, &stop);
    mdump(dumpsim_file, start, stop);
    break;

  case '?':
    help();
    break;
  case 'Q':
  case 'q':
    printf("Bye.\n");
    exit(0);

  case 'R':
  case 'r':
    if (buffer[1] == 'd' || buffer[1] == 'D')
	    rdump(dumpsim_file);
    else {
	    scanf("%d", &cycles);
	    run(cycles);
    }
    break;

  default:
    printf("Invalid Command\n");
    break;
  }
}

/***************************************************************/
/*                                                             */
/* Procedure : init_memory                                     */
/*                                                             */
/* Purpose   : Zero out the memory array                       */
/*                                                             */
/***************************************************************/
void init_memory() {                                           
  int i;

  for (i=0; i < WORDS_IN_MEM; i++) {
    MEMORY[i][0] = 0;
    MEMORY[i][1] = 0;
  }
}

/**************************************************************/
/*                                                            */
/* Procedure : load_program                                   */
/*                                                            */
/* Purpose   : Load program and service routines into mem.    */
/*                                                            */
/**************************************************************/
void load_program(char *program_filename) {                   
  FILE * prog;
  int ii, word, program_base;

  /* Open program file. */
  prog = fopen(program_filename, "r");
  if (prog == NULL) {
    printf("Error: Can't open program file %s\n", program_filename);
    exit(-1);
  }

  /* Read in the program. */
  if (fscanf(prog, "%x\n", &word) != EOF)
    program_base = word >> 1;
  else {
    printf("Error: Program file is empty\n");
    exit(-1);
  }

  ii = 0;
  while (fscanf(prog, "%x\n", &word) != EOF) {
    /* Make sure it fits. */
    if (program_base + ii >= WORDS_IN_MEM) {
	    printf("Error: Program file %s is too long to fit in memory. %x\n",
             program_filename, ii);
	    exit(-1);
    }

    /* Write the word to memory array. */
    MEMORY[program_base + ii][0] = word & 0x00FF;
    MEMORY[program_base + ii][1] = (word >> 8) & 0x00FF;
    ii++;
  }

  if (CURRENT_LATCHES.PC == 0) CURRENT_LATCHES.PC = (program_base << 1);

  printf("Read %d words from program into memory.\n\n", ii);
}

/************************************************************/
/*                                                          */
/* Procedure : initialize                                   */
/*                                                          */
/* Purpose   : Load machine language program                */ 
/*             and set up initial state of the machine.     */
/*                                                          */
/************************************************************/
void initialize(char *program_filename, int num_prog_files) { 
  int i;

  init_memory();
  for ( i = 0; i < num_prog_files; i++ ) {
    load_program(program_filename);
    while(*program_filename++ != '\0');
  }
  CURRENT_LATCHES.Z = 1;  
  NEXT_LATCHES = CURRENT_LATCHES;
    
  RUN_BIT = TRUE;
}

/***************************************************************/
/*                                                             */
/* Procedure : main                                            */
/*                                                             */
/***************************************************************/
int main(int argc, char *argv[]) {                              
  FILE * dumpsim_file;

  /* Error Checking */
  if (argc < 2) {
    printf("Error: usage: %s <program_file_1> <program_file_2> ...\n",
           argv[0]);
    exit(1);
  }

  printf("LC-3b Simulator\n\n");

  initialize(argv[1], argc - 1);

  if ( (dumpsim_file = fopen( "dumpsim", "w" )) == NULL ) {
    printf("Error: Can't open dumpsim file\n");
    exit(-1);
  }

  while (1)
    get_command(dumpsim_file);
    
}

/***************************************************************/
/* Do not modify the above code.
   You are allowed to use the following global variables in your
   code. These are defined above.

   MEMORY

   CURRENT_LATCHES
   NEXT_LATCHES

   You may define your own local/global variables and functions.
   You may use the functions to get at the control bits defined
   above.

   Begin your code here 	  			       */

/***************************************************************/

void toBinary(int num, char result[]){
    int temp;
    if(num < 0){
      temp = num;
      num = -1*num;
    }
    int i = strlen(result)-1;
    while(num > 0 && i>=0){
      if(num%2 == 1){
        result[i] = '1';
      }
      else{
        result[i] = '0';
      }
      num = num/2;
      i -= 1;
    }
    if(temp < 0){
      int j = strlen(result)-1;
      int invert = 0;
      while(result[j] != '1'){
        j-=1;
      }
      j-=1;
      while(j >= 0){
        if(result[j] == '0'){
          result[j] = '1';
        }
        else{
          result[j] = '0';
        }
        j -= 1;
      }
    }
}

int binToNumS(char* operand){
    int result = 0;
    int len = strlen(operand);
    int i = strlen(operand) - 1;
    while(i >= 0){
      int bit = operand[i] - '0';
      if(i == 0){result += -1*pow(2, len-1-i)*bit;}
      else{result += pow(2, len-1-i)*bit;}
      i -= 1;
    }
    return result;
}

int binToNumUS(char* operand){
    int result = 0;
    int len = strlen(operand);
    int i = strlen(operand) - 1;
    while(i >= 0){
      int bit = operand[i] - '0';
      result += pow(2, len-1-i)*bit;
      i -= 1;
    }
    return result;
}

int getReg(char* operand){
  if(strcmp(operand, "000") == 0){
    return 0;
  }
  if(strcmp(operand, "001") == 0){
    return 1;
  }
  if(strcmp(operand, "010") == 0){
    return 2;
  }
  if(strcmp(operand, "011") == 0){
    return 3;
  }
  if(strcmp(operand, "100") == 0){
    return 4;
  }
  if(strcmp(operand, "101") == 0){
    return 5;
  }
  if(strcmp(operand, "110") == 0){
    return 6;
  }
  if(strcmp(operand, "111") == 0){
    return 7;
  }
}

void updateCC(int result){
  if(result == 0){
    NEXT_LATCHES.N = 0;
    NEXT_LATCHES.Z = 1;
    NEXT_LATCHES.P = 0;
  }
  else if((result < 0) || (result >= pow(2,15))){
    NEXT_LATCHES.N = 1;
    NEXT_LATCHES.Z = 0;
    NEXT_LATCHES.P = 0;
  }
  else{
    NEXT_LATCHES.N = 0;
    NEXT_LATCHES.Z = 0;
    NEXT_LATCHES.P = 1;
  }
}

void decode_and_execute(char* inst){

  char opcode[5];
  strncpy(opcode, inst, 4);
  opcode[4] = '\0';
  
  //add
  if(strcmp(opcode, "0001") == 0){
    char dr[4];
    strncpy(dr, inst+4, 3);
    dr[3] = '\0';
    int drnum = getReg(dr);

    char sr1[4];
    strncpy(sr1, inst+7, 3);
    sr1[3] = '\0';
    int sr1num = getReg(sr1);

    int res;
    if(inst[10] == '1'){
      char imm5[6];
      strncpy(imm5, inst+11, 5);
      imm5[5] = '\0';
      int imVal = binToNumS(imm5);

      res = CURRENT_LATCHES.REGS[sr1num] + imVal;
    }
    else{
      char sr2[4];
      strncpy(sr2, inst+13, 3);
      sr2[3] = '\0';
      int sr2num = getReg(sr2);

      res = CURRENT_LATCHES.REGS[sr1num] + CURRENT_LATCHES.REGS[sr2num];
    }
    res = Low16bits(res);
    
    NEXT_LATCHES.REGS[drnum] = res;
    updateCC(res);
    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
  }

  //and
  else if(strcmp(opcode, "0101") == 0){
    char dr[4];
    strncpy(dr, inst+4, 3);
    dr[3] = '\0';
    int drnum = getReg(dr);

    char sr1[4];
    strncpy(sr1, inst+7, 3);
    sr1[3] = '\0';
    int sr1num = getReg(sr1);

    int res;
    if(inst[10] == '1'){
      char imm5[6];
      strncpy(imm5, inst+11, 5);
      imm5[5] = '\0';
      int imVal = binToNumS(imm5);

      res = CURRENT_LATCHES.REGS[sr1num] & imVal;
    }
    else{
      char sr2[4];
      strncpy(sr2, inst+13, 3);
      sr2[3] = '\0';
      int sr2num = getReg(sr2);

      res = CURRENT_LATCHES.REGS[sr1num] & CURRENT_LATCHES.REGS[sr2num];
    }
    res = Low16bits(res);
    
    NEXT_LATCHES.REGS[drnum] = res;
    updateCC(res);
    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;    
  }

  //br, nop
  else if(strcmp(opcode, "0000") == 0){
    if((inst[4] == '1' && CURRENT_LATCHES.N) 
    || (inst[5] == '1' && CURRENT_LATCHES.Z) 
    || (inst[6] == '1' && CURRENT_LATCHES.P)){
      char offset9[10];
      strncpy(offset9, inst+7, 9);
      offset9[9] = '\0';
      int offset = binToNumS(offset9);

      NEXT_LATCHES.PC = (CURRENT_LATCHES.PC + 2) + (offset << 1);
    }
    else{
      NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
    }
  }

  //jmp, ret
  else if(strcmp(opcode, "1100") == 0){
    char br[4];
    strncpy(br, inst+7, 3);
    br[3] = '\0';
    int brnum = getReg(br);

    NEXT_LATCHES.PC = CURRENT_LATCHES.REGS[brnum];
  }

  //jsr(r)
  else if(strcmp(opcode, "0100") == 0){
    NEXT_LATCHES.REGS[7] = CURRENT_LATCHES.PC + 2;

    if(inst[4] == '0'){
      char br[4];
      strncpy(br, inst+7, 3);
      br[3] = '\0';
      int brnum = getReg(br);

      NEXT_LATCHES.PC = CURRENT_LATCHES.REGS[brnum];
    }
    else{
      char offset11[12];
      strncpy(offset11, inst+5, 11);
      offset11[11] = '\0';
      int offset = binToNumS(offset11);

      NEXT_LATCHES.PC = (CURRENT_LATCHES.PC + 2) + (offset << 1);
    }
  }

  //ldb
  else if(strcmp(opcode, "0010") == 0){
    char dr[4];
    strncpy(dr, inst+4, 3);
    dr[3] = '\0';
    int drnum = getReg(dr);

    char br[4];
    strncpy(br, inst+7, 3);
    br[3] = '\0';
    int brnum = getReg(br);

    char boffset6[7];
    strncpy(boffset6, inst+10, 6);
    boffset6[6] = '\0';
    int offset = binToNumS(boffset6);

    int res;
    int mem = CURRENT_LATCHES.REGS[brnum];

    int n_byte;
    if(mem%2 == 1){
      if(offset%2 == 1){
        n_byte = 0;
      }
      else{
        n_byte = 1;
      }
    }
    else{
      n_byte = offset%2;
    }
    
    res = MEMORY[(mem + offset) >> 1][n_byte];

    if(res >= 128){
      res = res | 0xff00;
    }
    else{
      res = res & 0x00ff;
    }

    res = Low16bits(res);
    NEXT_LATCHES.REGS[drnum] = res;
    updateCC(res);
    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
  }

  //ldw
  else if(strcmp(opcode, "0110") == 0){
    char dr[4];
    strncpy(dr, inst+4, 3);
    dr[3] = '\0';
    int drnum = getReg(dr);

    char br[4];
    strncpy(br, inst+7, 3);
    br[3] = '\0';
    int brnum = getReg(br);

    char boffset6[7];
    strncpy(boffset6, inst+10, 6);
    boffset6[6] = '\0';
    int offset = binToNumS(boffset6);

    int res;
    int mem = CURRENT_LATCHES.REGS[brnum] + (offset<<1);
    int lsb = MEMORY[mem >> 1][0];
    int msb = MEMORY[mem >> 1][1] << 8;
    res = lsb+msb;

    res = Low16bits(res);
    NEXT_LATCHES.REGS[drnum] = res;
    updateCC(res);
    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
  }

  //lea
  else if(strcmp(opcode, "1110") == 0){
    char dr[4];
    strncpy(dr, inst+4, 3);
    dr[3] = '\0';
    int drnum = getReg(dr);

    char offset9[10];
    strncpy(offset9, inst+7, 9);
    offset9[9] = '\0';
    int offset = binToNumS(offset9);

    int res = (CURRENT_LATCHES.PC+2) + (offset<<1); 
    res = Low16bits(res);

    NEXT_LATCHES.REGS[drnum] = res;
    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;   
  }

  //shf: lshf, rshfa, rsfhl
  else if(strcmp(opcode, "1101") == 0){
    char dr[4];
    strncpy(dr, inst+4, 3);
    dr[3] = '\0';
    int drnum = getReg(dr);

    char sr1[4];
    strncpy(sr1, inst+7, 3);
    sr1[3] = '\0';
    int sr1num = getReg(sr1);

    char amount4[5];
    strncpy(amount4, inst+12, 4);
    amount4[4] = '\0';
    int shftVal = binToNumUS(amount4);

    int res;
    if(inst[11] == '0'){
      res = CURRENT_LATCHES.REGS[sr1num] << shftVal;
    }
    else{
      if(inst[10] == '0'){
        res = CURRENT_LATCHES.REGS[sr1num] >> shftVal;
      }
      else{
        int msb = pow(2,15);
        int sign = CURRENT_LATCHES.REGS[sr1num] & msb;
        res = CURRENT_LATCHES.REGS[sr1num];
        while(shftVal > 0){
          res = (res >> 1) | sign;
          shftVal -= 1;
        }
      }
    } 
    res = Low16bits(res);
    
    NEXT_LATCHES.REGS[drnum] = res;
    updateCC(res);
    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
  }

  //stb
  else if(strcmp(opcode, "0011") == 0){
    char sr[4];
    strncpy(sr, inst+4, 3);
    sr[3] = '\0';
    int srnum = getReg(sr);

    char br[4];
    strncpy(br, inst+7, 3);
    br[3] = '\0';
    int brnum = getReg(br);

    char boffset6[7];
    strncpy(boffset6, inst+10, 6);
    boffset6[6] = '\0';
    int offset = binToNumS(boffset6);   

    int val = CURRENT_LATCHES.REGS[srnum] & 0x00ff;

    int mem = CURRENT_LATCHES.REGS[brnum];

    int n_byte;
    if(mem%2 == 1){
      if(offset%2 == 1){
        n_byte = 0;
      }
      else{
        n_byte = 1;
      }
    }
    else{
      n_byte = offset%2;
    }

    MEMORY[(mem + offset) >> 1][n_byte] = val;

    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
  }

  //stw
  else if(strcmp(opcode, "0111") == 0){
    char sr[4];
    strncpy(sr, inst+4, 3);
    sr[3] = '\0';
    int srnum = getReg(sr);

    char br[4];
    strncpy(br, inst+7, 3);
    br[3] = '\0';
    int brnum = getReg(br);

    char boffset6[7];
    strncpy(boffset6, inst+10, 6);
    boffset6[6] = '\0';
    int offset = binToNumS(boffset6);

    int val = CURRENT_LATCHES.REGS[srnum];
    int mem = CURRENT_LATCHES.REGS[brnum] + (offset<<1);

    MEMORY[mem >> 1][0] = (val & 0x00ff);
    MEMORY[mem >> 1][1] = (val >> 8) & 0x00ff;

    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
  }

  //trap
  else if(strcmp(opcode, "1111") == 0){
    NEXT_LATCHES.REGS[7] = CURRENT_LATCHES.PC + 2;
    NEXT_LATCHES.PC = 0;
  }

  //xor, not
  else if(strcmp(opcode, "1001") == 0){
    char dr[4];
    strncpy(dr, inst+4, 3);
    dr[3] = '\0';
    int drnum = getReg(dr);

    char sr1[4];
    strncpy(sr1, inst+7, 3);
    sr1[3] = '\0';
    int sr1num = getReg(sr1);

    int res;
    if(inst[10] == '1'){
      char imm5[6];
      strncpy(imm5, inst+11, 5);
      imm5[5] = '\0';
      int imVal = binToNumS(imm5);

      res = CURRENT_LATCHES.REGS[sr1num] ^ imVal;
    }
    else{
      char sr2[4];
      strncpy(sr2, inst+13, 3);
      sr2[3] = '\0';
      int sr2num = getReg(sr2);

      res = CURRENT_LATCHES.REGS[sr1num] ^ CURRENT_LATCHES.REGS[sr2num];
    }
    res = Low16bits(res);
    
    NEXT_LATCHES.REGS[drnum] = res;
    updateCC(res);
    NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
  }

  //error
  else{
    printf("Error: Opcode not found\n");
  }

}


void process_instruction(){
  /*  function: process_instruction - one instruction
   *  
   *    Process one instruction at a time  
   *       -Fetch one instruction
   *       -Decode 
   *       -Execute
   *       -Update NEXT_LATCHES
   */     

   int msb = MEMORY[CURRENT_LATCHES.PC >> 1][1];
   int lsb = MEMORY[CURRENT_LATCHES.PC >> 1][0];
   char instruct[] = "00000000";
   char lower[] = "00000000";
   toBinary(msb, instruct);
   toBinary(lsb, lower);
   strcat(instruct, lower);
   decode_and_execute(instruct);
}