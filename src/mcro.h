/* Pre-assembler, error detection and macro layout */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "data_handling.h"


#define MAX_LENGTH 81 /* Maximum line length */
#define MMAX 32 /* Max macro name (as a label) */

typedef struct m { /* A data structure that will contain the macros */
	char name_mcro[MMAX]; /* The name of the macro */
	char* content_mcro; /* Macro content */
	int content_size;
	struct m* next;
}Mcro;

/* A function that handles the allocation of the macros */
int process(FILE* source_File, FILE* extended_file);

/*A function that checks for an invalid character error after defining or terminating a macro*/
int Invalid_char(char* s);

/* A function that deletes white characters at the beginning of a line */
void removeLeading_spaces(char* line); 

/* A function that checks whether the current line is a call to a macro*/
Mcro* is_mcro(char* s, Mcro* haed);

/* A function that frees the allocated macro memory */
void free_macros(Mcro* head);

