/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] Tyler Silva	
 * [TERM] FALL 2026
 * 
 ****************************************/
#include "parser.h"

int main(int argc, const char *argv[]) { 
	if (argc < 2) { 
		printf("Usage: %s <filename>\n", argv[0]);
		return 1;
	}
	FILE *file = fopen(argv[1], "r");
	if (file == NULL){ 
		printf("Error: Cannot open file requested\n");
		return 1;
	}
	parse(file);
	
	fclose(file);
	return 0;
}


