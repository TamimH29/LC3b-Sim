/*
    Name 1: Tamim Hasan
    UTEID 1: th34492
*/

/***************************************************************/
/*                                                             */
/*   LC-3b Simulator                                           */
/*                                                             */
/*   EE 460N - Lab 5                                           */
/*   The University of Texas at Austin                         */
/*                                                             */
/***************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/***************************************************************/
/*                                                             */
/* Files:  ucode        Microprogram file                      */
/*         pagetable    page table in LC-3b machine language   */
/*         isaprogram   LC-3b machine language program file    */
/*                                                             */
/***************************************************************/

/***************************************************************/
/* These are the functions you'll have to write.               */
/***************************************************************/

void eval_micro_sequencer();
void cycle_memory();
void eval_bus_drivers();
void drive_bus();
void latch_datapath_values();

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
/* Definition of the control store layout.                     */
/***************************************************************/
#define CONTROL_STORE_ROWS 64
#define INITIAL_STATE_NUMBER 18

/***************************************************************/
/* Definition of bit order in control store word.              */
/***************************************************************/
enum CS_BITS {                                                  
    IRD,
    COND2, COND1, COND0,
    CheckINT,
    CheckEXC,
    J5, J4, J3, J2, J1, J0,
    LD_MAR,
    LD_MDR,
    LD_IR,
    LD_BEN,
    LD_REG,
    LD_CC,
    LD_PC,
    GATE_PC,
    GATE_MDR,
    GATE_ALU,
    GATE_MARMUX,
    GATE_SHF,
    PCMUX1, PCMUX0,
    DRMUX1, DRMUX0,
    SR1MUX1, SR1MUX0,
    ADDR1MUX,
    ADDR2MUX1, ADDR2MUX0,
    MARMUX,
    ALUK2, ALUK1, ALUK0,
    MIO_EN,
    R_W,
    DATA_SIZE,
    LSHF1,
    SetPROT,
    SetUNAL,
    LD_Vector,
    LD_SSP,
    LD_USP,
    LD_PSR,
    GATE_SP,
    GATE_VT,
    GATE_PSR,
    PSRMUX,
/* MODIFY: you have to add all your new control signals */
    CONTROL_STORE_BITS
} CS_BITS;

/***************************************************************/
/* Functions to get at the control bits.                       */
/***************************************************************/
int GetIRD(int *x)           { return(x[IRD]); }
int GetCOND(int *x)          { return((x[COND2] << 2) + (x[COND1] << 1) + x[COND0]); }
int GetCheckINT(int *x)      { return(x[CheckINT]); }
int GetCheckEXC(int *x)      { return(x[CheckEXC]); }
int GetJ(int *x)             { return((x[J5] << 5) + (x[J4] << 4) +
				      (x[J3] << 3) + (x[J2] << 2) +
				      (x[J1] << 1) + x[J0]); }
int GetLD_MAR(int *x)        { return(x[LD_MAR]); }
int GetLD_MDR(int *x)        { return(x[LD_MDR]); }
int GetLD_IR(int *x)         { return(x[LD_IR]); }
int GetLD_BEN(int *x)        { return(x[LD_BEN]); }
int GetLD_REG(int *x)        { return(x[LD_REG]); }
int GetLD_CC(int *x)         { return(x[LD_CC]); }
int GetLD_PC(int *x)         { return(x[LD_PC]); }
int GetGATE_PC(int *x)       { return(x[GATE_PC]); }
int GetGATE_MDR(int *x)      { return(x[GATE_MDR]); }
int GetGATE_ALU(int *x)      { return(x[GATE_ALU]); }
int GetGATE_MARMUX(int *x)   { return(x[GATE_MARMUX]); }
int GetGATE_SHF(int *x)      { return(x[GATE_SHF]); }
int GetPCMUX(int *x)         { return((x[PCMUX1] << 1) + x[PCMUX0]); }
int GetDRMUX(int *x)         { return((x[DRMUX1] << 1) + (x[DRMUX0])); }
int GetSR1MUX(int *x)        { return((x[SR1MUX1] << 1) + (x[SR1MUX0])); }
int GetADDR1MUX(int *x)      { return(x[ADDR1MUX]); }
int GetADDR2MUX(int *x)      { return((x[ADDR2MUX1] << 1) + x[ADDR2MUX0]); }
int GetMARMUX(int *x)        { return(x[MARMUX]); }
int GetALUK(int *x)          { return((x[ALUK2] << 2) + (x[ALUK1] << 1) + x[ALUK0]); }
int GetMIO_EN(int *x)        { return(x[MIO_EN]); }
int GetR_W(int *x)           { return(x[R_W]); }
int GetDATA_SIZE(int *x)     { return(x[DATA_SIZE]); } 
int GetLSHF1(int *x)         { return(x[LSHF1]); }
int GetSetPROT(int *x)       { return(x[SetPROT]); }
int GetSetUNAL(int *x)       { return(x[SetUNAL]); }
int GetLD_Vector(int *x)     { return(x[LD_Vector]); }
int GetLD_SSP(int *x)        { return(x[LD_SSP]); }
int GetLD_USP(int *x)        { return(x[LD_USP]); }
int GetLD_PSR(int *x)        { return(x[LD_PSR]); }
int GetGATE_SP(int *x)       { return(x[GATE_SP]); }
int GetGATE_VT(int *x)       { return(x[GATE_VT]); }
int GetGATE_PSR(int *x)      { return(x[GATE_PSR]); } 
int GetPSRMUX(int *x)        { return(x[PSRMUX]); }
/* MODIFY: you can add more Get functions for your new control signals */

/***************************************************************/
/* The control store rom.                                      */
/***************************************************************/
int CONTROL_STORE[CONTROL_STORE_ROWS][CONTROL_STORE_BITS];

/***************************************************************/
/* Main memory.                                                */
/***************************************************************/
/* MEMORY[A][0] stores the least significant byte of word at word address A
   MEMORY[A][1] stores the most significant byte of word at word address A 
   There are two write enable signals, one for each byte. WE0 is used for 
   the least significant byte of a word. WE1 is used for the most significant 
   byte of a word. */

#define WORDS_IN_MEM    0x2000 /* 32 frames */ 
#define MEM_CYCLES      5
int MEMORY[WORDS_IN_MEM][2];

/***************************************************************/

/***************************************************************/

/***************************************************************/
/* LC-3b State info.                                           */
/***************************************************************/
#define LC_3b_REGS 8

int RUN_BIT;	/* run bit */
int BUS;	/* value of the bus */

typedef struct System_Latches_Struct{

int PC,		/* program counter */
    MDR,	/* memory data register */
    MAR,	/* memory address register */
    IR,		/* instruction register */
    N,		/* n condition bit */
    Z,		/* z condition bit */
    P,		/* p condition bit */
    BEN;        /* ben register */

int READY;	/* ready bit */
  /* The ready bit is also latched as you dont want the memory system to assert it 
     at a bad point in the cycle*/

int REGS[LC_3b_REGS]; /* register file. */

int MICROINSTRUCTION[CONTROL_STORE_BITS]; /* The microintruction */

int STATE_NUMBER; /* Current State Number - Provided for debugging */ 

/* For lab 4 */
//int INTV; /* Interrupt vector register */
//int EXCV; /* Exception vector register */
/* MODIFY: You may add system latches that are required by your implementation */
int VECTOR;
int SSP; /* Initial value of system stack pointer */
int USP;
int PSR;
int EXC;
int PROT;
int UNAL;
int INTFLAG;

/* For lab 5 */
int PTBR; /* This is initialized when we load the page table */
int VA;   /* Temporary VA register */
/* MODIFY: you should add here any other registers you need to implement virtual memory */

} System_Latches;

/* Data Structure for Latch */

System_Latches CURRENT_LATCHES, NEXT_LATCHES;

/* For lab 5 */
#define PAGE_NUM_BITS 9
#define PTE_PFN_MASK 0x3E00
#define PTE_VALID_MASK 0x0004
#define PAGE_OFFSET_MASK 0x1FF

/***************************************************************/
/* A cycle counter.                                            */
/***************************************************************/
int CYCLE_COUNT;

/***************************************************************/
/*                                                             */
/* Procedure : help                                            */
/*                                                             */
/* Purpose   : Print out a list of commands.                   */
/*                                                             */
/***************************************************************/
void help() {                                                    
    printf("----------------LC-3bSIM Help-------------------------\n");
    printf("go               -  run program to completion       \n");
    printf("run n            -  execute program for n cycles    \n");
    printf("mdump low high   -  dump memory from low to high    \n");
    printf("rdump            -  dump the register & bus values  \n");
    printf("?                -  display this help menu          \n");
    printf("quit             -  exit the program                \n\n");
}

/***************************************************************/
/*                                                             */
/* Procedure : cycle                                           */
/*                                                             */
/* Purpose   : Execute a cycle                                 */
/*                                                             */
/***************************************************************/
void cycle() {                                                

  eval_micro_sequencer();   
  cycle_memory();
  eval_bus_drivers();
  drive_bus();
  latch_datapath_values();

  CURRENT_LATCHES = NEXT_LATCHES;

  CYCLE_COUNT++;
}

/***************************************************************/
/*                                                             */
/* Procedure : run n                                           */
/*                                                             */
/* Purpose   : Simulate the LC-3b for n cycles.                 */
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
/* Purpose   : Simulate the LC-3b until HALTed.                 */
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

    printf("\nMemory content [0x%0.4x..0x%0.4x] :\n", start, stop);
    printf("-------------------------------------\n");
    for (address = (start >> 1); address <= (stop >> 1); address++)
	printf("  0x%0.4x (%d) : 0x%0.2x%0.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
    printf("\n");

    /* dump the memory contents into the dumpsim file */
    fprintf(dumpsim_file, "\nMemory content [0x%0.4x..0x%0.4x] :\n", start, stop);
    fprintf(dumpsim_file, "-------------------------------------\n");
    for (address = (start >> 1); address <= (stop >> 1); address++)
	fprintf(dumpsim_file, " 0x%0.4x (%d) : 0x%0.2x%0.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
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
    printf("Cycle Count  : %d\n", CYCLE_COUNT);
    printf("PC           : 0x%0.4x\n", CURRENT_LATCHES.PC);
    printf("IR           : 0x%0.4x\n", CURRENT_LATCHES.IR);
    printf("STATE_NUMBER : 0x%0.4x\n\n", CURRENT_LATCHES.STATE_NUMBER);
    printf("BUS          : 0x%0.4x\n", BUS);
    printf("MDR          : 0x%0.4x\n", CURRENT_LATCHES.MDR);
    printf("MAR          : 0x%0.4x\n", CURRENT_LATCHES.MAR);
    printf("CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
    printf("Registers:\n");
    for (k = 0; k < LC_3b_REGS; k++)
	printf("%d: 0x%0.4x\n", k, CURRENT_LATCHES.REGS[k]);
    printf("\n");

    /* dump the state information into the dumpsim file */
    fprintf(dumpsim_file, "\nCurrent register/bus values :\n");
    fprintf(dumpsim_file, "-------------------------------------\n");
    fprintf(dumpsim_file, "Cycle Count  : %d\n", CYCLE_COUNT);
    fprintf(dumpsim_file, "PC           : 0x%0.4x\n", CURRENT_LATCHES.PC);
    fprintf(dumpsim_file, "IR           : 0x%0.4x\n", CURRENT_LATCHES.IR);
    fprintf(dumpsim_file, "STATE_NUMBER : 0x%0.4x\n\n", CURRENT_LATCHES.STATE_NUMBER);
    fprintf(dumpsim_file, "BUS          : 0x%0.4x\n", BUS);
    fprintf(dumpsim_file, "MDR          : 0x%0.4x\n", CURRENT_LATCHES.MDR);
    fprintf(dumpsim_file, "MAR          : 0x%0.4x\n", CURRENT_LATCHES.MAR);
    fprintf(dumpsim_file, "CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
    fprintf(dumpsim_file, "Registers:\n");
    for (k = 0; k < LC_3b_REGS; k++)
	fprintf(dumpsim_file, "%d: 0x%0.4x\n", k, CURRENT_LATCHES.REGS[k]);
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
/* Procedure : init_control_store                              */
/*                                                             */
/* Purpose   : Load microprogram into control store ROM        */ 
/*                                                             */
/***************************************************************/
void init_control_store(char *ucode_filename) {                 
    FILE *ucode;
    int i, j, index;
    char line[200];

    printf("Loading Control Store from file: %s\n", ucode_filename);

    /* Open the micro-code file. */
    if ((ucode = fopen(ucode_filename, "r")) == NULL) {
	printf("Error: Can't open micro-code file %s\n", ucode_filename);
	exit(-1);
    }

    /* Read a line for each row in the control store. */
    for(i = 0; i < CONTROL_STORE_ROWS; i++) {
	if (fscanf(ucode, "%[^\n]\n", line) == EOF) {
	    printf("Error: Too few lines (%d) in micro-code file: %s\n",
		   i, ucode_filename);
	    exit(-1);
	}

	/* Put in bits one at a time. */
	index = 0;

	for (j = 0; j < CONTROL_STORE_BITS; j++) {
	    /* Needs to find enough bits in line. */
	    if (line[index] == '\0') {
		printf("Error: Too few control bits in micro-code file: %s\nLine: %d\n",
		       ucode_filename, i);
		exit(-1);
	    }
	    if (line[index] != '0' && line[index] != '1') {
		printf("Error: Unknown value in micro-code file: %s\nLine: %d, Bit: %d\n",
		       ucode_filename, i, j);
		exit(-1);
	    }

	    /* Set the bit in the Control Store. */
	    CONTROL_STORE[i][j] = (line[index] == '0') ? 0:1;
	    index++;
	}

	/* Warn about extra bits in line. */
	if (line[index] != '\0')
	    printf("Warning: Extra bit(s) in control store file %s. Line: %d\n",
		   ucode_filename, i);
    }
    printf("\n");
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
/**************************************************************/
/*                                                            */
/* Procedure : load_program                                   */
/*                                                            */
/* Purpose   : Load program and service routines into mem.    */
/*                                                            */
/**************************************************************/
void load_program(char *program_filename, int is_virtual_base) {                   
    FILE * prog;
    int ii, word, program_base, pte, virtual_pc;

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

    if (is_virtual_base) {
      if (CURRENT_LATCHES.PTBR == 0) {
	printf("Error: Page table base not loaded %s\n", program_filename);
	exit(-1);
      }

      /* convert virtual_base to physical_base */
      virtual_pc = program_base << 1;
      pte = (MEMORY[(CURRENT_LATCHES.PTBR + (((program_base << 1) >> PAGE_NUM_BITS) << 1)) >> 1][1] << 8) | 
	     MEMORY[(CURRENT_LATCHES.PTBR + (((program_base << 1) >> PAGE_NUM_BITS) << 1)) >> 1][0];

      printf("virtual base of program: %04x\npte: %04x\n", program_base << 1, pte);
		if ((pte & PTE_VALID_MASK) == PTE_VALID_MASK) {
	      program_base = (pte & PTE_PFN_MASK) | ((program_base << 1) & PAGE_OFFSET_MASK);
   	   printf("physical base of program: %x\n\n", program_base);
	      program_base = program_base >> 1; 
		} else {
   	   printf("attempting to load a program into an invalid (non-resident) page\n\n");
			exit(-1);
		}
    }
    else {
      /* is page table */
     CURRENT_LATCHES.PTBR = program_base << 1;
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
	MEMORY[program_base + ii][1] = (word >> 8) & 0x00FF;;
	ii++;
    }

    if (CURRENT_LATCHES.PC == 0 && is_virtual_base) 
      CURRENT_LATCHES.PC = virtual_pc;

    printf("Read %d words from program into memory.\n\n", ii);
}

/***************************************************************/
/*                                                             */
/* Procedure : initialize                                      */
/*                                                             */
/* Purpose   : Load microprogram and machine language program  */ 
/*             and set up initial state of the machine.        */
/*                                                             */
/***************************************************************/
void initialize(char *argv[], int num_prog_files) { 
    int i;
    init_control_store(argv[1]);

    init_memory();
    for ( i = 0; i < num_prog_files; i++ ) {
	load_program(argv[i + 2]);
    }
    CURRENT_LATCHES.Z = 1;
    CURRENT_LATCHES.STATE_NUMBER = INITIAL_STATE_NUMBER;
    memcpy(CURRENT_LATCHES.MICROINSTRUCTION, CONTROL_STORE[INITIAL_STATE_NUMBER], sizeof(int)*CONTROL_STORE_BITS);
    CURRENT_LATCHES.SSP = 0x3000; /* Initial value of system stack pointer */
    CURRENT_LATCHES.PSR = 0x8002;
    CURRENT_LATCHES.INTFLAG = 0;
    CURRENT_LATCHES.UNAL = 0;
    CURRENT_LATCHES.PROT = 0;
    CURRENT_LATCHES.EXC = 0;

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
    if (argc < 3) {
	printf("Error: usage: %s <micro_code_file> <program_file_1> <program_file_2> ...\n",
	       argv[0]);
	exit(1);
    }

    printf("LC-3b Simulator\n\n");

    initialize(argv, argc - 2);

    if ( (dumpsim_file = fopen( "dumpsim", "w" )) == NULL ) {
	printf("Error: Can't open dumpsim file\n");
	exit(-1);
    }

    while (1)
	get_command(dumpsim_file);

}

/***************************************************************/
/* Do not modify the above code, except for the places indicated 
   with a "MODIFY:" comment.

   Do not modify the rdump and mdump functions.

   You are allowed to use the following global variables in your
   code. These are defined above.

   CONTROL_STORE
   MEMORY
   BUS

   CURRENT_LATCHES
   NEXT_LATCHES

   You may define your own local/global variables and functions.
   You may use the functions to get at the control bits defined
   above.

   Begin your code here 	  			       */
/***************************************************************/

int current_mem_cycles = 0;

void latch_nextNum(int state){
    NEXT_LATCHES.STATE_NUMBER = state;
    memcpy(NEXT_LATCHES.MICROINSTRUCTION, CONTROL_STORE[state], sizeof(int)*CONTROL_STORE_BITS);
}

int SEXT(int num, int bitsize){
    if(bitsize == 5){
        if((num & 16) != 0){
            num = (num | -32);
        }
        num = Low16bits(num);
    }
    else if(bitsize == 6){
        if((num & 32) != 0){
            num = (num | -64);
        }
        num = Low16bits(num);
    }
    else if(bitsize == 9){
        if((num & 256) != 0){
            num = num | -512;
        }
        num = Low16bits(num);
    }
    else if(bitsize == 11){
        if((num & 1024) != 0){
            num = num | -2048;
        }
        num = Low16bits(num);
    }
    else if(bitsize == 8){
        if((num & 128) != 0){
            num = num | -256;
        }
        num = Low16bits(num);
    }
    else{
        num = num;
    }
    return num;
}


void eval_micro_sequencer() {

  /* 
   * Evaluate the address of the next state according to the 
   * micro sequencer logic. Latch the next microinstruction.
   */
   int stateNum = CURRENT_LATCHES.STATE_NUMBER;

   int cond = GetCOND(CURRENT_LATCHES.MICROINSTRUCTION);
   int cond0 = cond & 1;
   int cond1 = (cond & 2) >> 1;
   int cond2 = (cond & 4) >> 2;
   int jBits = GetJ(CURRENT_LATCHES.MICROINSTRUCTION);

   int privilege = ((cond2) && (!cond1) && (!cond0) && (CURRENT_LATCHES.PSR & 32768)) << 3;
   int branch = ((!cond2) && (cond1) && (!cond0) && (CURRENT_LATCHES.BEN)) << 2;
   int ready = ((!cond2) && (!cond1) && (cond0) && (CURRENT_LATCHES.READY)) << 1;
   int addrMode = (!cond2) && (cond1) && (cond0) && (CURRENT_LATCHES.IR & 2048);

   int nextRes = jBits;
   nextRes = nextRes | addrMode;
   nextRes = nextRes | ready;
   nextRes = nextRes | branch;
   nextRes = nextRes | privilege;
   
   int opCode = (CURRENT_LATCHES.IR & 61440) >> 12;
   
   int ird = GetIRD(CURRENT_LATCHES.MICROINSTRUCTION);

   int nextStateNum = 0;
   if(ird == 1){
    nextStateNum = opCode;
   }
   else{
    nextStateNum = nextRes;
   }

   int chkInt = GetCheckINT(CURRENT_LATCHES.MICROINSTRUCTION);
   int chkEXC = GetCheckEXC(CURRENT_LATCHES.MICROINSTRUCTION);
   if(((CURRENT_LATCHES.EXC & chkEXC) == 1) || ((CURRENT_LATCHES.INTFLAG & chkInt) == 1)){
    nextStateNum = 56;
   }
   else{
    nextStateNum = nextStateNum;
   }

   latch_nextNum(nextStateNum);
}


void cycle_memory() {
 
  /* 
   * This function emulates memory and the WE logic. 
   * Keep track of which cycle of MEMEN we are dealing with.  
   * If fourth, we need to latch Ready bit at the end of 
   * cycle to prepare microsequencer for the fifth cycle.  
   */
   int mio_en = GetMIO_EN(CURRENT_LATCHES.MICROINSTRUCTION);

   if(mio_en == 1){
    current_mem_cycles = current_mem_cycles+1;
    if(current_mem_cycles == 4){
        NEXT_LATCHES.READY = 1;
    }
    if(current_mem_cycles == 5){
        if(GetR_W(CURRENT_LATCHES.MICROINSTRUCTION) == 0){
            int lower_byte = MEMORY[CURRENT_LATCHES.MAR >> 1][0];
            int upper_byte = (MEMORY[CURRENT_LATCHES.MAR >> 1][1]) << 8;
            NEXT_LATCHES.MDR = lower_byte + upper_byte;
        }
        else{
            if(GetDATA_SIZE(CURRENT_LATCHES.MICROINSTRUCTION) == 0){
                int byte = (CURRENT_LATCHES.MAR & 1);
                MEMORY[CURRENT_LATCHES.MAR >> 1][byte] = CURRENT_LATCHES.MDR;
            }
            else{
                MEMORY[CURRENT_LATCHES.MAR >> 1][0] = (CURRENT_LATCHES.MDR & 255);
                MEMORY[CURRENT_LATCHES.MAR >> 1][1] = (CURRENT_LATCHES.MDR & 65280) >> 8;
            }
        }
        current_mem_cycles = 0;
        NEXT_LATCHES.READY = 0;
    }
   }

}

int GATE_MARMUX_VAL, GATE_PC_VAL, GATE_ALU_VAL, GATE_SHF_VAL, GATE_MDR_VAL, GATE_PSR_VAL, GATE_SP_VAL, GATE_VT_VAL;
int ADDER_OUT; //used for both GATE_MARMUX_VAL evaluation and LD.PC (PCMUX) select

void eval_bus_drivers() {

  /* 
   * Datapath routine emulating operations before driving the bus.
   * Evaluate the input of tristate drivers 
   *         Gate_MARMUX,
   *		 Gate_PC,
   *		 Gate_ALU,
   *		 Gate_SHF,
   *		 Gate_MDR.
   */    

   /////////////////////GATE_PC//////////////////////////
   GATE_PC_VAL = CURRENT_LATCHES.PC;

   ////////////////////GATE_ALU//////////////////////////
   int ALU_result, sr1, sr2, regNum1, regNum2, imm5;

    //Get operand A (sr1) --> also used for ALU, SHF, and MARMUX
   if(GetSR1MUX(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    regNum1 = (CURRENT_LATCHES.IR & 448) >> 6;
    sr1 = CURRENT_LATCHES.REGS[regNum1];
   }
   else if(GetSR1MUX(CURRENT_LATCHES.MICROINSTRUCTION) == 2){
    sr1 = CURRENT_LATCHES.REGS[6];
   }
   else{
    regNum1 = (CURRENT_LATCHES.IR & 3584) >> 9;
    sr1 = CURRENT_LATCHES.REGS[regNum1];
   }

    //Get operand B
   if((CURRENT_LATCHES.IR & 32) != 0){
    imm5 = (CURRENT_LATCHES.IR & 31);
    sr2 = SEXT(imm5, 5);
   }
   else{
    regNum2 = (CURRENT_LATCHES.IR & 7);
    sr2 = CURRENT_LATCHES.REGS[regNum2];
   }

    //ALU Instruction
   int ALU_code = GetALUK(CURRENT_LATCHES.MICROINSTRUCTION);
   if(ALU_code == 0){
    ALU_result = sr1 + sr2;
   }
   else if(ALU_code == 1){
    ALU_result = (sr1 & sr2);
   }
   else if(ALU_code == 2){
    ALU_result = (sr1 ^ sr2);
   }
   else if(ALU_code == 3){
    ALU_result = sr1;
   }
   else if(ALU_code == 4){
    ALU_result = sr1 + 2;
   }
   else if(ALU_code == 5){
    ALU_result = sr1 - 2;
   }
   else{
    ALU_result = 0;
   }

   GATE_ALU_VAL = Low16bits(ALU_result);

   ///////////////////GATE_SHF//////////////////////////
   int SHFT_result;
   //use sr1 for shift source --> don't change

   int SHFT_type = (CURRENT_LATCHES.IR & 48) >> 4;
   int SHFT_val = (CURRENT_LATCHES.IR & 15);

   //lshf, rshfl, rshfa
   if(SHFT_type == 0){
    SHFT_result = (sr1 << SHFT_val);
   }
   else if(SHFT_type == 1){
    SHFT_result = (sr1 >> SHFT_val);
   }
   else{
    int sign = (sr1 & 32768);
    SHFT_result = sr1;
    while(SHFT_val > 0){
        SHFT_result = (SHFT_result >> 1) | sign;
        SHFT_val -= 1;
    }
   }

   GATE_SHF_VAL = Low16bits(SHFT_result);

   ////////////////////GATE_MDR//////////////////////////
   int data_size = GetDATA_SIZE(CURRENT_LATCHES.MICROINSTRUCTION);
   int mar0 = (CURRENT_LATCHES.MAR & 1);

   if(data_size == 0){
    if(mar0 == 0){
        GATE_MDR_VAL = (CURRENT_LATCHES.MDR & 255);
        GATE_MDR_VAL = SEXT(GATE_MDR_VAL, 8);
    }
    else{
        GATE_MDR_VAL = (CURRENT_LATCHES.MDR & 65280) >> 8;
        GATE_MDR_VAL = SEXT(GATE_MDR_VAL, 8);
    }
   }
   else{
    GATE_MDR_VAL = CURRENT_LATCHES.MDR;
   }

   GATE_MDR_VAL = Low16bits(GATE_MDR_VAL);

   ///////////////////////GATE_MARMUX/////////////////////
   int addr1mux_val, addr2mux_val, marmux_result;

   //evaluate addr1mux
   int addr1mux_select = GetADDR1MUX(CURRENT_LATCHES.MICROINSTRUCTION);
   if(addr1mux_select == 0){
    addr1mux_val = CURRENT_LATCHES.PC;
   }
   else{
    addr1mux_val = sr1;
   }

   //evaluate addr2mux
   int addr2mux_select = GetADDR2MUX(CURRENT_LATCHES.MICROINSTRUCTION);
   if(addr2mux_select == 0){
    addr2mux_val = 0;
   }
   else if(addr2mux_select == 1){
    int offset6 = (CURRENT_LATCHES.IR & 63);
    addr2mux_val = SEXT(offset6, 6);
   }
   else if(addr2mux_select == 2){
    int offset9 = (CURRENT_LATCHES.IR & 511);
    addr2mux_val = SEXT(offset9, 9);
   }
   else{
    int offset11 = (CURRENT_LATCHES.IR & 2047);
    addr2mux_val = SEXT(offset11, 11);
   }

   //evaluate adder
   int lshift = GetLSHF1(CURRENT_LATCHES.MICROINSTRUCTION);
   if(lshift == 1){
    addr2mux_val = addr2mux_val << 1;
   }
   ADDER_OUT = Low16bits(addr1mux_val + addr2mux_val);

   //evaluate marmux
   int trapvect = (CURRENT_LATCHES.IR & 255) << 1;
   int marmux_select = GetMARMUX(CURRENT_LATCHES.MICROINSTRUCTION);
   if(marmux_select == 0){
    marmux_result = trapvect;
   }
   else{
    marmux_result = ADDER_OUT;
   }

   GATE_MARMUX_VAL = Low16bits(marmux_result);

   //////////////////////GATE_PSR////////////////////////////
   GATE_PSR_VAL = CURRENT_LATCHES.PSR;

   /////////////////////GATE_SP/////////////////////////////
   int SPselect = ((CURRENT_LATCHES.IR >> 12) == 8);
   if(SPselect == 1){
    GATE_SP_VAL = CURRENT_LATCHES.USP;
   }
   else{
    GATE_SP_VAL = CURRENT_LATCHES.SSP;
   }

   GATE_SP_VAL = Low16bits(GATE_SP_VAL);

   ////////////////////GATE_VT///////////////////////////////
   GATE_VT_VAL = 512 + (CURRENT_LATCHES.VECTOR << 1);

   GATE_VT_VAL = Low16bits(GATE_VT_VAL);

}


void drive_bus() {

  /* 
   * Datapath routine for driving the bus from one of the 5 possible 
   * tristate drivers. 
   */
   if(GetGATE_MARMUX(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS = GATE_MARMUX_VAL;
   }
   else if(GetGATE_PC(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS = GATE_PC_VAL;
   }
   else if(GetGATE_ALU(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS = GATE_ALU_VAL;
   }
   else if(GetGATE_SHF(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS = GATE_SHF_VAL;
   }
   else if(GetGATE_MDR(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS =  GATE_MDR_VAL;
   }
   else if(GetGATE_PSR(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS = GATE_PSR_VAL;
   }
   else if(GetGATE_SP(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS = GATE_SP_VAL;
   }
   else if(GetGATE_VT(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    BUS = GATE_VT_VAL;
   }
   else{
    BUS = 0;
   }

}


void latch_datapath_values() {

  /* 
   * Datapath routine for computing all functions that need to latch
   * values in the data path at the end of this cycle.  Some values
   * require sourcing the bus; therefore, this routine has to come 
   * after drive_bus.
   * LD.MAR, LD.MDR, LD.IR, LD.BEN, LD.REG, LD.CC, LD.PC
   * DRMUX (REG), PCMUX (PC)
   */

   ////////////////////MAR///////////////////////
   int ldmar = GetLD_MAR(CURRENT_LATCHES.MICROINSTRUCTION);
   if(ldmar == 1){
    NEXT_LATCHES.MAR = BUS;
   }

   ///////////////////MDR///////////////////////
   int ldmdr = GetLD_MDR(CURRENT_LATCHES.MICROINSTRUCTION);
   int mem_en = GetMIO_EN(CURRENT_LATCHES.MICROINSTRUCTION);
   int data_size = GetDATA_SIZE(CURRENT_LATCHES.MICROINSTRUCTION);

   if(ldmdr == 1){
    if(mem_en == 0){ //load from bus and logic
        if(data_size == 0){
            NEXT_LATCHES.MDR = (BUS & 255);
        }
        else{
            NEXT_LATCHES.MDR = BUS;
        }
    }
    //load from memory is covered in cycle_memory() 
   }

   ////////////////////IR////////////////////////////
   int ldir = GetLD_IR(CURRENT_LATCHES.MICROINSTRUCTION);
   if(ldir == 1){
    NEXT_LATCHES.IR = BUS;
   }

   ////////////////////BEN///////////////////////////
   int ldben = GetLD_BEN(CURRENT_LATCHES.MICROINSTRUCTION);
   int ir11 = (CURRENT_LATCHES.IR & 2048) >> 11;
   int ir10 = (CURRENT_LATCHES.IR & 1024) >> 10;
   int ir9 = (CURRENT_LATCHES.IR & 512) >> 9;

   if(ldben == 1){
    NEXT_LATCHES.BEN = (ir11 & CURRENT_LATCHES.N) || (ir10 & CURRENT_LATCHES.Z) || (ir9 & CURRENT_LATCHES.P);
   }

   ///////////////////REGS///////////////////////////
   int ldreg = GetLD_REG(CURRENT_LATCHES.MICROINSTRUCTION);
   int drmux_select = GetDRMUX(CURRENT_LATCHES.MICROINSTRUCTION);

   if(ldreg == 1){
    if(drmux_select == 0){
        int drnum = (CURRENT_LATCHES.IR & 3584) >> 9;
        NEXT_LATCHES.REGS[drnum] = BUS;
    }
    else if(drmux_select == 1){
        NEXT_LATCHES.REGS[7] = BUS;
    }
    else{
        NEXT_LATCHES.REGS[6] = BUS;
    }
   }

   /////////////////////PC////////////////////////////
   int ldpc = GetLD_PC(CURRENT_LATCHES.MICROINSTRUCTION);
   int pcmux_select = GetPCMUX(CURRENT_LATCHES.MICROINSTRUCTION);

   if(ldpc == 1){
    if(pcmux_select == 0){
        NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
    }
    else if(pcmux_select == 1){
        NEXT_LATCHES.PC = BUS;
    }
    else if(pcmux_select == 2){
        NEXT_LATCHES.PC = ADDER_OUT;
    }
    else{
        NEXT_LATCHES.PC = CURRENT_LATCHES.PC - 2;
    }
   }

   ////////////////////CC////////////////////////////
   int ldcc = GetLD_CC(CURRENT_LATCHES.MICROINSTRUCTION);
   int ldpsr = GetLD_PSR(CURRENT_LATCHES.MICROINSTRUCTION);
   int psr_select = GetPSRMUX(CURRENT_LATCHES.MICROINSTRUCTION);
   
   if(ldcc == 1){
    if(BUS == 0){
        NEXT_LATCHES.N = 0;
        NEXT_LATCHES.Z = 1;
        NEXT_LATCHES.P = 0;
      }
      else if((BUS < 0) || (BUS >= 32768)){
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

   /////////////////VECTOR//////////////////////////
   int ldvec = GetLD_Vector(CURRENT_LATCHES.MICROINSTRUCTION);
   if(ldvec == 1){
    int vecOut;
    if(CURRENT_LATCHES.EXC == 1){
        if(CURRENT_LATCHES.PROT == 1){
            vecOut = 2;
        }
        else{
            vecOut = 3;
        }
    }
    else{
        if((CURRENT_LATCHES.STATE_NUMBER) == 10 || (CURRENT_LATCHES.STATE_NUMBER) == 11){
            vecOut = 4;
        }
        else{
            vecOut = 1;
        }
    }
    NEXT_LATCHES.VECTOR = vecOut;

    /*acknowledge exception or interrupt to be addressed*/
    if(vecOut == 1){
        NEXT_LATCHES.INTFLAG = 0;
    }
    if(vecOut == 2 || vecOut == 3){
        NEXT_LATCHES.PROT = 0;
        NEXT_LATCHES.UNAL = 0;
    }
   }
   
   

   ///////////////////SSP////////////////////////////
   int sr, regNum;
   if(GetSR1MUX(CURRENT_LATCHES.MICROINSTRUCTION) == 1){
    regNum = (CURRENT_LATCHES.IR & 448) >> 6;
    sr = CURRENT_LATCHES.REGS[regNum];
   }
   else if(GetSR1MUX(CURRENT_LATCHES.MICROINSTRUCTION) == 2){
    sr = CURRENT_LATCHES.REGS[6];
   }
   else{
    regNum = (CURRENT_LATCHES.IR & 3584) >> 9;
    sr = CURRENT_LATCHES.REGS[regNum];
   }
   //sr also used for USP

   int ldssp = GetLD_SSP(CURRENT_LATCHES.MICROINSTRUCTION);
   if(ldssp == 1){
    NEXT_LATCHES.SSP = sr;
   }

   ////////////////////USP///////////////////////////
   int ldusp = GetLD_USP(CURRENT_LATCHES.MICROINSTRUCTION);
   if(ldusp == 1){
    NEXT_LATCHES.USP = sr;
   }

   ////////////////////PSR/////////////////////////////
   if(ldpsr == 1){
    if(psr_select == 0){
        NEXT_LATCHES.PSR = (CURRENT_LATCHES.PSR & 32767);
    }
    else{
        NEXT_LATCHES.PSR = BUS;
        NEXT_LATCHES.N = (NEXT_LATCHES.PSR & 4) >> 2;
        NEXT_LATCHES.Z = (NEXT_LATCHES.PSR & 2) >> 1;
        NEXT_LATCHES.P = (NEXT_LATCHES.PSR & 1);
    }
   }

   if(ldcc == 1){
    int nzpbits = (NEXT_LATCHES.N << 2) + (NEXT_LATCHES.Z << 1) + (NEXT_LATCHES.P);
    NEXT_LATCHES.PSR = (CURRENT_LATCHES.PSR & 65528) + nzpbits;
   }

   /////////////////////PROT//////////////////////////
   int setprot = GetSetPROT(CURRENT_LATCHES.MICROINSTRUCTION);
   if(setprot == 1){
    NEXT_LATCHES.PROT = ((BUS < 12288) && (CURRENT_LATCHES.PSR & 32768));
   }

   ////////////////////UNAL/////////////////////////
   int setunal = GetSetUNAL(CURRENT_LATCHES.MICROINSTRUCTION);
   if(setunal == 1){
    NEXT_LATCHES.UNAL = (BUS & 1);
   }

   /////////////////////EXC/////////////////////////
   NEXT_LATCHES.EXC = (NEXT_LATCHES.PROT || NEXT_LATCHES.UNAL);

   /////////////////////INTFLAG/////////////////////
   if(CYCLE_COUNT == 299){
    NEXT_LATCHES.INTFLAG = 1;
   }

}