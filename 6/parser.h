/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] Tyler Silva
 * [TERM] FALL 2026
 * 
 ****************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>


#define MAX_LINE_LENGTH  200

/** function prototypes **/
char *strip(char *s);

void parse(FILE * file);

void is_Atype(const char *); 

void is_Label(const char *); 

void is_Ctype(const char *); 


