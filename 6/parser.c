/****************************************
 * C-ploration for CS 271
 * 
 * [NAME] Tyler Silva
 * [TERM] FALL 2026
 * 
 ****************************************/
#include "parser.h"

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

void parse(FILE * file){
	char line[MAX_LINE_LENGTH];
	unsigned int line_num = 0;  
	unsigned int instr_num = 0; 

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
		} else {
			continue;
		}

		printf("%u: %c  %s\n", instr_num, inst_type, line);
		instr_num++;
	}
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









