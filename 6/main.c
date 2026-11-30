/****************************************
 * C-ploration for CS 271
 * 
 * [NAME] Tyler Silva	
 * [TERM] FALL 2026
 * 
 ****************************************/
#include "parser.h"
#include "error.h"

int main(int argc, const char *argv[]) { 
	if (argc != 2) {
		exit_program(EXIT_INCORRECT_ARGUMENTS, argv[0]);
	}

	FILE *file = fopen(argv[1], "r");
	if (file == NULL) {
		exit_program(EXIT_CANNOT_OPEN_FILE, argv[1]);
	}
	parse(file);

	symtable_print_labels();

	fclose(file);
	return 0;
}


