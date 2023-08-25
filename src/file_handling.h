/* file handling files, opening and deleting - when necessary and closing */
#include <stdio.h>
#include <string.h>
#include "mcro.h"
#include "first_pass.h"
#include "second_pass.h"
#include "assembler.h"


/* Function for handling macro files, opening the source file and the extended file and handling them. */
char* file_mcro(char* file_pointer, int* er);

/* A function that handles opening the am file for reading. */
int file_am(char* am_name, word* code, word* data, labels* label, labels_ex_en* llabel);

/* A function that handles opening the output files for writing */
void files_sec (char* namef,  word* code, word* data, labels* label, labels_ex_en* llabel, int error);

