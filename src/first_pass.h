/* First pass, error checking, row type and sending to functions for handling accordingly */
#include <stdio.h>
#include <string.h>
#include "data_handling.h"
#include "code_handling.h"
#include "assembler.h"

#define MAX_LENGTH 81 /* Maximum line length */
#define MAX_TYPE 8 /* Maximum number of characters for a prompt or command */

enum names_operations{ /* Placing the opcode number for each instruction */
	MOV, CMP, ADD, SUB, NOT, CLR, LEA, INC, DEC, JMP, BNE, RED, PRN, JSR, RTS, STOP };

/* The first pass function sorts into guidance, instruction and label functions. */
int first_pass(FILE* am_file, word* code, word* data, labels* label, labels_ex_en* llabel);

/* A function that handles sentences starting with a label, checking for sorting errors and transferring to the appropriate function */
int labl (char* l,  char* namel, labels* label, int count_len, labels_ex_en* llabel, word* code, word* data);

/* A function to find a label, if the label exists a pointer to it will be returned, if it does not exist an additional member will be built at the end of the list of labels and a pointer to it will be returned */
labels* find_lable(labels* headl, char* la);

/* A function that handles the guiding sentences, sorting and transferring to the appropriate function for handling */
int directive (word* arr, char* p, char* type_directive,  int count_len, labels_ex_en* llabel);

/* A function that handles the instruction sentences, sorting and transferring to the appropriate function for handling */
int instruction (char* p, word* code, int count_len, int op);

/* A function that checks if the word is an instruction name and returns its opcode */
int find_instructions (char* firstwo);

