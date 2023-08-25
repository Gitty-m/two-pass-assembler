/* A file of functions for handling prompts, error detection and coding */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "assembler.h"

#define MAX_INT 10 /* Maximum integer */
#define MAX_POS_DA 2047 /* Maximum positive integer entered in 12 bits */
#define MIN_NEG_DA -2048 /* Maximum negative integer entered in 12 bits */

/* A function for handling data messages, checking for errors and writing to the data set */
int data_handling(word* arr , char* q, int count_l);

/* A function to handle the string prompt, error checking and writing to the data set */
int string_handling (word* arr , char* q, int count_l);

/* A function for handling with an entry prompt, correctness check and table entry */
int entry_handling(char* q, labels_ex_en* llabel, int count_l);

/* A function for handling with an extern prompt, correctness check and table extern */
int extern_handling(char* q, labels_ex_en* llabel, int count_l);

/* A function for finding a label, if the label exists a pointer to it will be returned, if it does not exist an additional member will be built at the end of the list of labels and a pointer to it will be returned*/
labels_ex_en* find_llable(labels_ex_en* headll, char* la);

/* function that checks if a macro or label name is invalid */
int Correct_name(char* name);



