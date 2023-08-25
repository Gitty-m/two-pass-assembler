/* Second pass, detection of additional errors, printing to the output file in base 64, and printing the label files */
#include <stdio.h>
#include <string.h>
#include "assembler.h"

#define BEGIN_MEM 100 /* The memory address where the program starts */
#define MAX_MEM 924 /* CPU memory limitation */

/* Second pass function, detection of errors in labels, encoding to base 64 and printing to input files */
int second_pass(FILE* ob_file, FILE* ext_file , FILE* ent_file, word* code, word* data, labels* label, labels_ex_en* llabel,  int* e1, int* e2);

/* A function that receives a label name, goes through the array of labels and looks for whether it has been defined */
int find_ent(labels* label, char* lname);

/* A function that accepts the name of an external label and searches the code table to see if it has been used */
int find_ext(FILE* ext_file, word* code, char* lname);

/* Function encoding first word to base 64 and printing to the output file */
void fw_Coding(FILE* ob_file, unsigned int are, unsigned int taddress, unsigned int opcode, unsigned int saddress);

/* Label word or immediate number encoding function to base 64 and printing to the output file */
void mw_Coding(FILE* ob_file, unsigned int are, unsigned int oprand);

/* Function to encode a register word to base 64 and print to the output file */
void rw_Coding(FILE* ob_file, unsigned int are, unsigned int targetr, unsigned int sourcer);

/* A function to encode a data word to base 64 and print to the output file */
void dw_Coding(FILE* ob_file, unsigned int datab);

/* The function to convert the number to base 64 */
char base64_encode(unsigned char six_bits);
