/****************************************
 * C-ploration for CS 271
 * 
 * [NAME] Tyler Silva
 * [TERM] FALL 2026
 * 
 ****************************************/
#include "parser.h"
#include "hack.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>	

char *strip(char *s){	

	char s_new[MAX_LINE_LENGTH];
	int i = 0;

	for (char *s2 = s; *s2; s2++) {
		if (*s2 == '/' && *(s2 + 1) == '/') {
			break;
		}
		else if (!isspace((unsigned char)*s2)) {
			s_new[i++] = *s2;
		}
	}
	s_new[i] = '\0';
	
	strcpy(s, s_new);
	return s;	
}

int parse(FILE * file, instruction *instructions){
	char line[MAX_LINE_LENGTH];
	unsigned int line_num = 0;  
	unsigned int instr_num = 0;
	instruction instr;

	add_predefined_symbols();
	while (fgets(line, sizeof(line), file)) {
		line_num++;

		if (instr_num > MAX_INSTRUCTIONS) {
			exit_program(EXIT_TOO_MANY_INSTRUCTIONS, MAX_INSTRUCTIONS + 1);
		}

		strip(line);

		if (!*line) {
			continue;
		}

		char inst_type;

		if (is_Atype(line)) {
			inst_type = 'A';

			if (!parse_A_instruction(line, &instr.instr.a)) {
				exit_program(EXIT_INVALID_A_INSTR, line_num, line);
			}
			instr.itype = INST_A;

			/*
			if (instr.instr.a.is_addr) {
				printf("A: %d\n", instr.instr.a.operand.address);
			} else {
				printf("A: %s\n", instr.instr.a.operand.label);
			}
			*/
		} else if (is_label(line)) {
			inst_type = 'L';

			char label[MAX_LABEL_LENGTH + 1];
			extract_label(line, label);
			strcpy(line, label);

			if (!isalpha((unsigned char)label[0])) {
				exit_program(EXIT_INVALID_LABEL, line_num, line);
			}

			if (symtable_find(label) != NULL) {
				exit_program(EXIT_SYMBOL_ALREADY_EXISTS, line_num, line);
			}

			symtable_insert(label, instr_num);
			continue;
		} else if (is_Ctype(line)) {
			inst_type = 'C';

			char tmp_line[MAX_LINE_LENGTH];
			strcpy(tmp_line, line);
			parse_C_instruction(tmp_line, &instr.instr.c);

			if (instr.instr.c.dest == DEST_INVALID) {
				exit_program(EXIT_INVALID_C_DEST, line_num, line);
			}
			if (instr.instr.c.comp == COMP_INVALID) {
				exit_program(EXIT_INVALID_C_COMP, line_num, line);
			}
			if (instr.instr.c.jump == JMP_INVALID) {
				exit_program(EXIT_INVALID_C_JUMP, line_num, line);
			}

			instr.itype = INST_C;

			// printf("C: d=%d, c=%d, j=%d\n", instr.instr.c.dest,
			// 	instr.instr.c.comp, instr.instr.c.jump);
		} else {
			continue;
		}

		(void)inst_type;
		instructions[instr_num++] = instr;
	}

	return instr_num;
}


bool is_Atype(const char *line) { 
	return line[0] == '@'; 
}


bool is_label(const char *line) { 
	size_t length = strlen(line); 

	return length >= 2 
		&& line[0] == '('
		&& line [length - 1] == ')';
}


bool is_Ctype(const char *line) { 
	return !is_Atype(line) && !is_label(line);
}

char *extract_label(const char *line, char *label) { 
	int i = 1; 
	int j = 0; 

	while (line[i] != ')' && line[i] != '\0') { 
		label[j] = line[i]; 
		i++; 
		j++; 
	}
	label[j] = '\0'; 
	return label;
}

void add_predefined_symbols() {
	for (int i = 0; i < NUM_PREDEFINED_SYMBOLS; i++) {
		predefined_symbol sym = predefined_symbols[i];
		symtable_insert(sym.name, sym.address);
	}
}

bool parse_A_instruction(const char *line, a_instruction *instr) {
	char *s = (char *)malloc(strlen(line));		/* no +1: we skip the '@' */
	strcpy(s, line + 1);

	char *s_end = NULL;
	long result = strtol(s, &s_end, 10);

	if (s == s_end) {
		instr->operand.label = (char *)malloc(strlen(line));
		strcpy(instr->operand.label, s);
		instr->is_addr = false;
	} else if (*s_end != 0) {
		free(s);
		return false;
	} else {
		instr->operand.address = result;
		instr->is_addr = true;
	}

	free(s);
	return true;
}

void parse_C_instruction(char *line, c_instruction *instr) {
	char *temp = strtok(line, ";");
	char *jump = strtok(NULL, ";");

	char *dest = strtok(temp, "=");
	char *comp = strtok(NULL, "=");

	/* no '=' in the line: the only token is actually the comp */
	if (comp == NULL) {
		comp = dest;
		dest = NULL;
	}

	int a = 0;
	instr->jump = str_to_jumpid(jump);
	instr->dest = str_to_destid(dest);
	instr->comp = str_to_compid(comp, &a);
	instr->a = (a == 0) ? 0 : 1;
}

opcode instruction_to_opcode(c_instruction instr) {
	opcode op = 0;
	op |= (7 << 13);			/* 111 prefix          */
	op |= (instr.a & 0x1) << 12;		/* a bit               */
	op |= (instr.comp & 0x3F) << 6;		/* c1..c6              */
	op |= (instr.dest & 0x7) << 3;		/* d1..d3              */
	op |= (instr.jump & 0x7);		/* j1..j3              */
	return op;
}

void assemble(const char * file_name, instruction* instructions, int num_instructions) {
	char out_name[strlen(file_name) + strlen(".hack") + 1];
	strcpy(out_name, file_name);
	strcat(out_name, ".hack");

	FILE *fout = fopen(out_name, "w");
	if (fout == NULL) {
		exit_program(EXIT_CANNOT_OPEN_FILE, out_name);
	}

	hack_addr next_var = 16;	/* variables start at RAM[16] */

	for (int i = 0; i < num_instructions; i++) {
		instruction *instr = &instructions[i];
		opcode op = 0;

		if (instr->itype == INST_A) {
			if (instr->instr.a.is_addr) {
				op = instr->instr.a.operand.address;
			} else {
				char *label = instr->instr.a.operand.label;
				Symbol *sym = symtable_find(label);

				if (sym == NULL) {
					/* new variable */
					symtable_insert(label, next_var);
					op = next_var++;
				} else {
					op = sym->addr;
				}

				free(label);
				instr->instr.a.operand.label = NULL;
			}
		} else if (instr->itype == INST_C) {
			op = instruction_to_opcode(instr->instr.c);
		}

		fprintf(fout, "%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n", OPCODE_TO_BINARY(op));
	}

	fclose(fout);
}
