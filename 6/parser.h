/****************************************
 * C-ploration for CS 271
 * 
 * [NAME] Tyler Silva
 * [TERM] FALL 2026
 * 
 ****************************************/
#ifndef __PARSER_H__
#define __PARSER_H__

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include "symtable.h"
#include "error.h"
#include "hack.h"

#define MAX_LINE_LENGTH  200
#define MAX_LABEL_LENGTH (MAX_LINE_LENGTH - 2)
#define MAX_HACK_ADDRESS INT16_MAX
#define MAX_INSTRUCTIONS MAX_HACK_ADDRESS

/** prototypes **/
char *strip(char *s);


bool is_Atype(const char *); 

bool is_label(const char *); 

bool is_Ctype(const char *); 

char *extract_label(const char *line, char* label);

void add_predefined_symbols(); 

typedef int16_t opcode; 

typedef enum instr_type {
	INST_INVALID = -1, 
	INST_A, 
	INST_C, 
} instr_type; 

typedef struct c_instruction { 
	opcode a:1; 
	opcode comp:7; 
	opcode dest:4; 
	opcode jump:4; 
} c_instruction; 

typedef struct a_instruction { 
	union { 
		hack_addr address; 
		char *label; 
	} operand; 

	bool is_addr; 
} a_instruction;

typedef struct instruction { 
	union { 
		a_instruction a; 
		c_instruction c; 
	} instr; 

	instr_type itype;
} instruction;

bool parse_A_instruction(const char *line, a_instruction *instr);

void parse_C_instruction(char *line, c_instruction *instr);

int parse(FILE * file, instruction *instructions);

opcode instruction_to_opcode(c_instruction instr);

void assemble(const char * file_name, instruction* instructions, int num_instructions);

#endif
