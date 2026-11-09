/****************************************
 * C-ploration for CS 271
 * 
 * [NAME] Tyler Silva
 * [TERM] FALL 2026
 * 
 ****************************************/
#ifndef PARSE_H
#define PARSE_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#define MAX_LINE_LENGTH  200
#define MAX_LABEL_LENGTH (MAX_LINE_LENGTH - 2)

/** prototypes **/
char *strip(char *s);

void parse(FILE * file);

bool is_Atype(const char *); 

bool is_label(const char *); 

bool is_Ctype(const char *); 

char *extract_label(const char *line, char* label);

typedef int16_t hack_addr; 

typedef int16_t opcode; 

typedef enum instr_type {
	INVALID = -1, 
	A_TYPE, 
	C_TYPE, 
} instr_type; 

typedef struct c_instruction { 
	opcode a:1; 
	opcode comp:6; 
	opcode dest:3; 
	opcode jump:3; 
} c_instruction; 

typedef struct a_instruction { 
	union { 
		hack_addr address; 
		char *label; 
	} value; 

	bool is_addr; 
} a_instruction;

typedef struct instruction { 
	union { 
		a_instruction a; 
		c_instruction c; 
	} value; 

	instr_type type; 
} instruction;

#endif
