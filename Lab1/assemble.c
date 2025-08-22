/*
    Name 1: Tamim Hasan
    UTEID 1: th34492
*/


#include <stdio.h> /* standard input/output library */
#include <stdlib.h> /* Standard C Library */
#include <string.h> /* String operations library */
#include <ctype.h> /* Library for useful character operations */
#include <limits.h> /* Library for definitions of common variable type characteristics */
#include <math.h>

//Define structs for opcode list and symbol table
typedef struct{
    char* name;
    char* opC;
} opcode;


#define MAX_LABEL_LEN 12    
#define MAX_SYMBOLS 255
typedef struct {
	int address;
	char label[MAX_LABEL_LEN + 1];
} TableEntry;

//Instantiate opcodes

const opcode ADD = {"add", "0001"};
const opcode AND = {"and", "0101"};

const opcode BR = {"br", "0000"};
const opcode BRnzp = {"brnzp", "0000"};
const opcode BRn = {"brn", "0000"};
const opcode BRz = {"brz", "0000"};
const opcode BRp = {"brp", "0000"};
const opcode BRnp = {"brnp", "0000"};
const opcode BRnz = {"brnz", "0000"};
const opcode BRzp = {"brzp", "0000"};

const opcode JMP = {"jmp", "1100"};
const opcode RET = {"ret", "1100"};
const opcode JSR = {"jsr", "0100"};
const opcode JSRR = {"jsrr", "0100"};

const opcode LDB = {"ldb", "0010"};
const opcode LDW = {"ldw", "0110"};
const opcode LEA = {"lea", "1110"};
const opcode RTI = {"rti", "1000"};

const opcode LSHF = {"lshf", "1101"};
const opcode RSHFL = {"rshfl", "1101"};
const opcode RHSFA = {"rshfa", "1101"};

const opcode STB = {"stb", "0011"};
const opcode STW = {"stw", "0111"};
const opcode TRAP = {"trap", "1111"};

const opcode XOR = {"xor", "1001"};
const opcode NOT = {"not", "1001"};
const opcode NOP = {"nop", "0000"};
const opcode HALT = {"halt", "1111"};

//create opcode list
opcode opList[] = {ADD, AND, BR, BRnzp, BRn, BRz, BRp, BRnp, BRnz, BRzp, JMP, RET, JSR, JSRR, LDB, LDW, LEA, RTI, LSHF, RSHFL, RHSFA, STB, STW, TRAP, XOR, NOT, NOP, HALT};

//initialize symbol table
TableEntry symbolTable[MAX_SYMBOLS];

//checks if valid opcode based on list above
int isOpcode(char* code){
    for(int i=0; i<(sizeof(opList)/sizeof(opList[0])); i++){
        if(strcmp(code, opList[i].name) == 0){
            return 1;
        }
    }
    return -1;
}

//returns corresponding binary opcode of opcode keyword 
char* getOpcode(char* code){
    for(int i=0; i<(sizeof(opList)/sizeof(opList[0])); i++){
        if(strcmp(code, opList[i].name) == 0){
            return opList[i].opC;
        }
    }
    return " ";    
}

int getLabelAddress(char* symbol){
    for(int i=0; i<(sizeof(symbolTable)/sizeof(symbolTable[0])); i++){
      if(strcmp(symbolTable[i].label, symbol) == 0){
          return symbolTable[i].address;
      }
    }
}

//converts char* datatype 'x' and '#' values to decimal int datatype
int toNum( char * pStr )
{
   char * t_ptr;
   char * orig_pStr;
   int t_length,k;
   int lNum, lNeg = 0;
   long int lNumLong;

   orig_pStr = pStr;
   if( *pStr == '#' )				/* decimal */
   { 
     pStr++;
     if( *pStr == '-' )				/* dec is negative */
     {
       lNeg = 1;
       pStr++;
     }
     t_ptr = pStr;
     t_length = strlen(t_ptr);
     for(k=0;k < t_length;k++)
     {
       if (!isdigit(*t_ptr))
       {
	 printf("Error: invalid decimal operand, %s\n",orig_pStr);
	 exit(4);
       }
       t_ptr++;
     }
     lNum = atoi(pStr);
     if (lNeg)
       lNum = -lNum;
 
     return lNum;
   }
   else if( *pStr == 'x' )	/* hex     */
   {
     pStr++;
     if( *pStr == '-' )				/* hex is negative */
     {
       lNeg = 1;
       pStr++;
     }
     t_ptr = pStr;
     t_length = strlen(t_ptr);
     for(k=0;k < t_length;k++)
     {
       if (!isxdigit(*t_ptr))
       {
	 printf("Error: invalid hex operand, %s\n",orig_pStr);
	 exit(4);
       }
       t_ptr++;
     }
     lNumLong = strtol(pStr, NULL, 16);    /* convert hex string into integer */
     lNum = (lNumLong > INT_MAX)? INT_MAX : lNumLong;
     if( lNeg )
       lNum = -lNum;
     return lNum;
   }
   else
   {
	printf( "Error: invalid operand, %s\n", orig_pStr);
	exit(4);  /* This has been changed from error code 3 to error code 4, see clarification 12 */
   }
}

//converts binary number to decimal
int binToNum(char* ins){
    int result = 0;
    int i = strlen(ins) - 1;
    while(i >= 0){
      int bit = ins[i] - '0';
      result += pow(2, 15-i)*bit;
      i -= 1;
    }
    return result;
}

//converts decimal number to binary
void toBinary(int num, char result[]){
    int temp = 0;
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

#define MAX_LINE_LENGTH 255
	enum
	{
	   DONE, OK, EMPTY_LINE
	};

//read and parse each line of code	
int	readAndParse( FILE * pInfile, char * pLine, char ** pLabel, char
	** pOpcode, char ** pArg1, char ** pArg2, char ** pArg3, char ** pArg4
	)
	{
	   char * lRet, * lPtr;
	   int i;
	   if( !fgets( pLine, MAX_LINE_LENGTH, pInfile ) )
		return( DONE );
	   for( i = 0; i < strlen( pLine ); i++ )
		pLine[i] = tolower( pLine[i] );
	   
	   *pLabel = *pOpcode = *pArg1 = *pArg2 = *pArg3 = *pArg4 = pLine + strlen(pLine);

	   lPtr = pLine;

	   while( *lPtr != ';' && *lPtr != '\0' &&
	   *lPtr != '\n' ) 
		lPtr++;

	   *lPtr = '\0';
	   if( !(lPtr = strtok( pLine, "\t\n ," ) ) ) 
		return( EMPTY_LINE );

	   if( isOpcode( lPtr ) == -1 && lPtr[0] != '.' ) 
	   {
		*pLabel = lPtr;
		if( !( lPtr = strtok( NULL, "\t\n ," ) ) ) return( OK );
	   }
	   
           *pOpcode = lPtr;

	   if( !( lPtr = strtok( NULL, "\t\n ," ) ) ) return( OK );
	   
           *pArg1 = lPtr;
	   
           if( !( lPtr = strtok( NULL, "\t\n ," ) ) ) return( OK );

	   *pArg2 = lPtr;
	   if( !( lPtr = strtok( NULL, "\t\n ," ) ) ) return( OK );

	   *pArg3 = lPtr;

	   if( !( lPtr = strtok( NULL, "\t\n ," ) ) ) return( OK );

	   *pArg4 = lPtr;

	   return( OK );
	}

  //assemble bits 11-0 of the instruction
  void getOperands(char *res, char *opcode, char *arg1,char *arg2, char *arg3, char *arg4, int PC){

      //case 1: add, and, xor, not
      if(strcmp(opcode, "and") == 0 || strcmp(opcode, "add") == 0 || strcmp(opcode, "xor") == 0 || strcmp(opcode, "not") == 0){
        char dr[] = "000";
        char sr1[] = "000";
        int drnum = arg1[1] - '0';
        int sr1num = arg2[1] - '0';
        toBinary(drnum, dr);
        toBinary(sr1num, sr1);
        strncpy(res, dr, 3);
        strncpy(res+3, sr1, 3);
        if(strcmp(opcode, "not") == 0){
          strncpy(res+6, "111111", 6);
        }
        else if(arg3[0] == 'x' || arg3[0] == '#'){
          strncpy(res+6, "1", 1);
          char imm5[] = "00000";
          int num = toNum(arg3);
          toBinary(num, imm5);
          strncpy(res+7, imm5, 5);
        }
        else{
          strncpy(res+6, "000", 3);
          char sr2[] = "000";
          int sr2num = arg3[1] - '0';
          toBinary(sr2num, sr2);
          strncpy(res+9, sr2, 3);
        }
      }

      //case 2: branches 
      else if(getOpcode(opcode) == "0000"){
          if(strcmp(opcode, "nop") == 0){
            strncpy(res, "000000000000", 12);
          }
          else{
            if(strcmp(opcode,"brnzp") == 0){strncpy(res, "111", 3);}
            else if(strcmp(opcode,"br") == 0){strncpy(res, "111", 3);}
            else if(strcmp(opcode,"brn") == 0){strncpy(res, "100", 3);}
            else if(strcmp(opcode,"brz") == 0){strncpy(res, "010", 3);}
            else if(strcmp(opcode,"brp") == 0){strncpy(res, "001", 3);}
            else if(strcmp(opcode,"brnp") == 0){strncpy(res, "101", 3);}
            else if(strcmp(opcode,"brnz") == 0){strncpy(res, "110", 3);}
            else if(strcmp(opcode,"brzp") == 0){strncpy(res, "011", 3);}
            else{strncpy(res, "000", 3);}
          
          int diff;
          if(isalnum(arg1[0])){
            int labAddress = getLabelAddress(arg1);
            diff = labAddress - (PC+1);
          }
          else{
            diff = toNum(arg1);
          }
          char imm9[] = "000000000";
          toBinary(diff,imm9);
          strncpy(res+3, imm9, 9);
        }
      }

      //case 3: load and store
      else if(strcmp(opcode, "ldb") == 0 || strcmp(opcode, "ldw") == 0 || strcmp(opcode, "stb") == 0 || strcmp(opcode, "stw") == 0){
        char dr[] = "000";
        char sr1[] = "000";
        int drnum = arg1[1] - '0';
        int sr1num = arg2[1] - '0';
        toBinary(drnum, dr);
        toBinary(sr1num, sr1);
        strncpy(res, dr, 3);
        strncpy(res+3, sr1, 3);

        char imm6[] = "000000";
        int num = toNum(arg3);
        toBinary(num, imm6);
        strncpy(res+6, imm6, 6);
      }

      //case 4: shifting
      else if(strcmp(opcode, "lshf") == 0 || strcmp(opcode, "rshfl") == 0 || strcmp(opcode, "rshfa") == 0){
        char dr[] = "000";
        char sr1[] = "000";
        int drnum = arg1[1] - '0';
        int sr1num = arg2[1] - '0';
        toBinary(drnum, dr);
        toBinary(sr1num, sr1);
        strncpy(res, dr, 3);
        strncpy(res+3, sr1, 3);

        if(strcmp(opcode, "lshf") == 0){
          strncpy(res+6, "00", 2);
        }
        else if(strcmp(opcode, "rshfl") == 0){
          strncpy(res+6, "01", 2);
        }
        else{
          strncpy(res+6, "11", 2);
        }

        char imm4[] = "0000";
        int num = toNum(arg3);
        toBinary(num, imm4);
        strncpy(res+8, imm4, 4);
      }

      //case 5: jmp, ret
      else if(strcmp(opcode, "jmp") == 0 || strcmp(opcode, "ret") == 0){
        if(strcmp(opcode, "ret") == 0){
          strncpy(res, "000111000000", 12);
        }
        else{
          strncpy(res, "000", 3);
          char sr1[] = "000";
          int sr1num = arg1[1] - '0';
          toBinary(sr1num, sr1);
          strncpy(res+3, sr1, 3);
          strncpy(res+6, "000000", 6);
        }
      }

      //case 6: jsr, jsrr
      else if(strcmp(opcode, "jsr") == 0 || strcmp(opcode, "jsrr") == 0){
        if(strcmp(opcode, "jsrr") == 0){
          strncpy(res, "000", 3);
          char sr1[] = "000";
          int sr1num = arg1[1] - '0';
          toBinary(sr1num, sr1);
          strncpy(res+3, sr1, 3);
          strncpy(res+6, "000000", 6);
        }
        else{
          strncpy(res, "1", 1);
          int diff;
          if(isalnum(arg1[0])){
            int labAddress = getLabelAddress(arg1);
            diff = labAddress - (PC+1);
          }
          else{
            diff = toNum(arg1);
          }
          char imm11[] = "00000000000";
          toBinary(diff,imm11);
          strncpy(res+1, imm11, 11);
          }
      }

      //case 7: lea
      else if(strcmp(opcode, "lea") == 0){
          char dr[] = "000";
          int drnum = arg1[1] - '0';
          toBinary(drnum, dr);
          strncpy(res, dr, 3);

          int diff;
          if(isalnum(arg2[0])){
            int labAddress = getLabelAddress(arg2);
            diff = labAddress - (PC+1);
          }
          else{
            diff = toNum(arg2);
          }
          char imm9[] = "000000000";
          toBinary(diff,imm9);
          strncpy(res+3, imm9, 9);
      }

      //case 8: trap, halt
      else if(strcmp(opcode, "trap") == 0 || strcmp(opcode, "halt") == 0){
        if(strcmp(opcode, "halt") == 0){
          strncpy(res, "000000100101", 12);
        }
        else{
          strncpy(res, "0000", 4);
          int trapvect = toNum(arg1);
          char trapbin[] = "00000000";
          toBinary(trapvect, trapbin);
          strncpy(res+4, trapbin, 8);
        }
      }

      //case 9: rti, nop
      else{
        if(strcmp(opcode, "rti") == 0){
          strncpy(res, "000000000000", 12);
        }
        else{
          printf("error\n");
        }
      }

  }

  //first pass: create symbol table for all labels
  void firstPass(FILE* lInfile){
      char lLine[MAX_LINE_LENGTH + 1], *lLabel, *lOpcode, *lArg1,
      *lArg2, *lArg3, *lArg4;

      int lRet;
      int PC;
      int started = 0;
      int index = 0;

      do
      {
      lRet = readAndParse( lInfile, lLine, &lLabel,
          &lOpcode, &lArg1, &lArg2, &lArg3, &lArg4 );
      if( lRet != DONE && lRet != EMPTY_LINE )
      {
        if(strcmp(lOpcode, ".orig") == 0){
          PC = toNum(lArg1);
          started = 1;
        }
        else if(strcmp(lOpcode, ".end") == 0){
          lRet = DONE;
        }
        else{
          if(started){
            if(isalnum(lLabel[0])){
              symbolTable[index].address = PC;
              strcpy(symbolTable[index].label, lLabel);
              index += 1;
            }
            PC += 1;
          }
        }
      }
      } while( lRet != DONE );
  }

  //second pass: assemble instructions
  void secondPass(FILE* lInfile, FILE* loutfile){
      char lLine[MAX_LINE_LENGTH + 1], *lLabel, *lOpcode, *lArg1,
      *lArg2, *lArg3, *lArg4;

      int lRet;
      int PC;
      int started = 0;
      int index = 0;

      do
      {
      lRet = readAndParse( lInfile, lLine, &lLabel,
          &lOpcode, &lArg1, &lArg2, &lArg3, &lArg4 );
      if( lRet != DONE && lRet != EMPTY_LINE )
      {
        if(strcmp(lOpcode, ".orig") == 0){
          PC = toNum(lArg1);
          fprintf(loutfile, "0x%.4X\n", PC);
          started = 1;
        }
        else if(strcmp(lOpcode, ".end") == 0){
          lRet = DONE;
        }
        else if(strcmp(lOpcode, ".fill") == 0){
          if(started){
            int instructNum = toNum(lArg1);
            if(instructNum < 0){
              char t[] = "0000000000000000";
              toBinary(instructNum, t);
              instructNum = binToNum(t);
            }
            fprintf(loutfile, "0x%.4X\n", instructNum);
            PC += 1;
          }
        }
        else{
          if(started){
            char instruct[17] = "";
            instruct[16] = '\0';
            char* opCode = getOpcode(lOpcode);
            strncpy(instruct, opCode, 4);
            getOperands(instruct + 4, lOpcode, lArg1, lArg2, lArg3, lArg4, PC);
            int instructNum = binToNum(instruct);
            fprintf(loutfile, "0x%.4X\n", instructNum);
            PC += 1;
          }
        }
      }
      } while( lRet != DONE );

  }


FILE * infile = NULL;
FILE * outfile = NULL;

int main(int argc, char* argv[]) {

    infile = fopen(argv[1], "r");
    outfile = fopen(argv[2], "w");
    
    if (!infile) {
      printf("Error: Cannot open file %s\n", argv[1]);
      exit(4);
    }
    if (!outfile) {
      printf("Error: Cannot open file %s\n", argv[2]);
      exit(4);
    }

    firstPass(infile);
    rewind(infile);
    secondPass(infile, outfile);

}