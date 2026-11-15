/****************************************
 * C-ploration for CS 271
 * 
 * [NAME] Tyler Silva
 * [TERM] FALL 2026
 * 
 ****************************************/
#include "parser.h"

// strip whitespace and // comments from a line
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

// read each line, add labels to the symtable
void parse(FILE * file){
	char line[MAX_LINE_LENGTH];
	unsigned int line_num = 0; // ROM address

	while (fgets(line, sizeof(line), file)) {
		strip(line);

		if (!*line) { 
			continue;
		}

		//char inst_type; 

		if (is_Atype(line)) { 
			//inst_type = 'A'; 
			line_num++;
		} else if (is_label(line)) { 
			//inst_type = 'L';

			char label[MAX_LABEL_LENGTH + 1]; 
			extract_label(line, label); 
			strcpy(line, label); 
			symtable_insert(line, line_num);

		} else if (is_Ctype(line)) { 
			//inst_type = 'C';
			line_num++;
		} else { 
			continue;
		}
		//printf("%c  %s\n", inst_type, line); 
	}
}

// @ means A-instruction
bool is_Atype(const char *line) { 
	return line[0] == '@'; 
}

// wrapped in ( )
bool is_label(const char *line) { 
	size_t length = strlen(line); 

	return length >= 2 
		&& line[0] == '('
		&& line [length - 1] == ')';
}

// anything else
bool is_Ctype(const char *line) { 
	return !is_Atype(line) && !is_label(line);
}

// copy what's inside the ( )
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





