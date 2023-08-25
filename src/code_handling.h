/* Treatment and coding file of teaching sentences */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "assembler.h"

#define MAX_POS_NUM 511 /* Maximum positive integer entered in 12 bits */
#define MIN_NEG_NUM -512 /* Maximum negative integer entered in 12 bits */

/* Function handling and encoding instruction sentences without operands */
void zero_operands_same(word* code, int op);

/* One operand instruction sentence handling and encoding function, identical addressing methods */
int One_operand_same(char* oper, word* code,  int count_len, int op);

/* Function handling and encoding instruction sentence one operand - prn */
int prn_function(char* oper, word* code, int count_len, int op);

/* Function handling and encoding instruction sentences Two operands, identical addressing methods */
int Two_operand_same(char* oper1, char* oper2, word* code, int count_len, int op);

/* Handling function and instruction sentence encoding two operands - cmp */
int cmp_function(char* oper1, char* oper2, word* code, int count_len, int op);

/* Handling function and instruction sentence encoding two operands - lea */
int lea_function(char* oper1, char* oper2, word* code,  int count_len, int op);

/* Register destination operand encoding function */
int reg_tar_coding(char* oper, word* code, int count_len);

/* Register source operand encoding function */
int reg_sour_coding(char* oper, word* code, int count_len);

/* Register integrity check function */
int register_correct (char* reg);

/* Label operand encoding function */
void leb_coding(char* oper, word* code);

/* immediate number operand encoding function */
int num_coding(char* oper, word* code, int count_len);

/* Instant number integrity check function */
int number_correct(char* num);
