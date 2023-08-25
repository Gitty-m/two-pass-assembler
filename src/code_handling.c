#include "code_handling.h"

void zero_operands_same(word* code, int op)
{
	/* encoding the word */
	code[ic].word_type.fw.are = 0;
	code[ic].word_type.fw.taddress = 0;
	code[ic].word_type.fw.opcode = op;
	code[ic].word_type.fw.saddress = 0;
	code[ic].type = FW;
	ic++;
}

int One_operand_same(char* oper, word* code, int count_len, int op)
{
	int ict = ic;
	int error = 0;
	/* Encoding the first word */
	code[ic].word_type.fw.are = 0;
	code[ic].word_type.fw.saddress = 0;
	code[ic].word_type.fw.opcode = op;
	code[ic].type = FW;
	ic++;
	if(oper[0] =='@'){ /* The operand is a register */
		code[ict].word_type.fw.taddress = 5;
		code[ic].type = RW;
		code[ic].word_type.rw.sourcer = 0;
		error = reg_tar_coding(oper, code, count_len);
	}
	else if(isalpha(oper[0])){ /* The operand is a label */ 
		code[ict].word_type.fw.taddress = 3;
		code[ic].type = MW;
		leb_coding(oper, code);
	}
	else{ /* Invalid operand */
		fprintf(stderr, "In line number %d, Invalid or missing operand\n", count_len);
		return ERROR;
	}
	return error;
}

int prn_function(char* oper, word* code,  int count_len, int op)
{	
	int ict = ic;
	int error = 0;
	/* Encoding the first word */
	code[ic].word_type.fw.are = 0;
	code[ic].word_type.fw.saddress = 0;
	code[ic].word_type.fw.opcode = op;
	code[ic].type = FW;
	ic++;
	if(oper[0] == '@'){ /* The operand is a register */
		code[ict].word_type.fw.saddress = 5;
		code[ic].type = RW;
		code[ic].word_type.rw.sourcer = 0;
		error = reg_tar_coding(oper, code, count_len);
	}
	else if(oper[0] == '-' || oper[0] == '+'  || isdigit(oper[0])){ /* The operand is an immediate number */
		code[ict].word_type.fw.taddress = 1;
		code[ic].type = MW;
		error = num_coding(oper, code, count_len);
	}
	else if(isalpha(oper[0])){ /* The operand is a label */
		code[ict].word_type.fw.taddress = 3;
		code[ic].type = MW;
		leb_coding(oper, code);
	}
	else{ /* Invalid operand */
		fprintf(stderr, "In line number %d, Invalid or missing operand\n", count_len);
		return ERROR;
	}
	return error;
}

int Two_operand_same(char* oper1, char* oper2, word* code, int count_len, int op)
{
	int error = 0;
	int ict = ic;
	/* Encoding the first word */
	code[ic].word_type.fw.are = 0;
	code[ic].word_type.fw.opcode = op;
	code[ic].type = FW;
	ic++;

	if(oper1[0] == '@'){ /* The operand is a register */
		code[ict].word_type.fw.saddress = 5;
		code[ic].type = RW;
		code[ic].word_type.rw.targetr = 0;
		code[ic].word_type.rw.sourcer = 0;
		error = reg_sour_coding(oper1, code, count_len);
	}
	else if(oper1[0] == '-' || oper1[0] == '+'  || isdigit(oper1[0])){ /* The operand is an immediate number */
		code[ict].word_type.fw.saddress = 1;
		code[ic].type = MW;
		error = num_coding(oper1, code, count_len);
	}
	else if(isalpha(oper1[0])){ /* The operand is a label */
		code[ict].word_type.fw.saddress = 3;
		code[ic].type = MW;
		leb_coding(oper1, code);
	}
	else{ /* Invalid operand */
		fprintf(stderr, "In line number %d, Invalid or missing sourcer operand \n", count_len);
		return ERROR;
	}
	if(oper2[0] == '@'){ /* The operand is a register */
		code[ict].word_type.fw.taddress = 5;
		if(oper1[0] == '@'){ /* If the first operand is also a register, write the additional register as a word */
			ic--;
		}
		code[ic].type = RW;
		error=  reg_tar_coding(oper2, code, count_len);
	}
	else if(isalpha(oper2[0])){ /* The operand is a label */
		code[ict].word_type.fw.taddress = 3;
		code[ic].type = MW;
		leb_coding(oper2, code);
	}
	else{ /* Invalid operand */
		printf("%s\n", oper2);
		fprintf(stderr, "In line number %d, Invalid or missing target operand\n", count_len);
		return ERROR;
	}
	return error;
}

int cmp_function(char* oper1, char* oper2, word* code,  int count_len, int op)
{
	int ict = ic;
	int error = 0;
	/* Encoding the first word */
	code[ic].word_type.fw.are = 0;
	code[ic].word_type.fw.opcode = op;
	code[ic].type = FW;
	ic++;
	if(oper1[0] == '@'){ /* The operand is a register */
		code[ict].word_type.fw.saddress = 5;
		code[ic].type = RW;
		code[ic].word_type.rw.targetr = 0;
		code[ic].word_type.rw.sourcer = 0;
		error =reg_sour_coding(oper1, code, count_len);
	}
	else if(oper1[0] == '-' || oper1[0] == '+'  || isdigit(oper1[0])){ /* The operand is an immediate number */
		code[ict].word_type.fw.saddress = 1;
		code[ic].type = MW;
		error = num_coding(oper1, code, count_len);
	}
	else if(isalpha(oper1[0])){ /* The operand is a label */
		code[ict].word_type.fw.saddress = 3;
		code[ic].type = MW;
		leb_coding(oper1, code);
	}
	else{ /* Invalid operand */
		fprintf(stderr, "In line number %d, Invalid or missing sourcer operand \n", count_len);
		return ERROR;
	}
	if(oper2[0] == '@'){ /* The operand is a register */
		code[ict].word_type.fw.taddress = 5;
		if(oper1[0] == '@'){
			ic--;
		}
		code[ic].type = RW;
		error=  reg_tar_coding(oper2, code, count_len);
	}
	else if(oper2[0] == '-' || oper2[0] == '+'  || isdigit(oper2[0])){ /* The operand is an immediate number */
		code[ict].word_type.fw.taddress = 1;
		code[ic].type = MW;
		error = num_coding(oper2, code, count_len);
	}
	else if(isalpha(oper2[0])){ /* The operand is a label */
		code[ict].word_type.fw.taddress = 3;
		code[ic].type = MW;
		leb_coding(oper2, code);
	}
	else{ /* Invalid operand */
		fprintf(stderr, "In line number %d, Invalid or missing target operand\n", count_len);
		return ERROR;
	}
	return error;
}

int lea_function(char* oper1, char* oper2, word* code,  int count_len, int op)
{
	int ict = ic;
	int error = 0;
	/* Encoding the first word */
	code[ic].word_type.fw.are = 0;
	code[ic].word_type.fw.opcode = op;
	code[ic].type = FW;
	ic++;
	if(isalpha(oper1[0])){ /* The operand is a label */
		code[ict].word_type.fw.saddress = 3;
		code[ic].type = MW;
		leb_coding(oper1, code);
	}
	else{ /* Invalid operand */
		fprintf(stderr, "In line number %d, Invalid or missing sourcer operand \n", count_len);
		return ERROR;
	}
	if(oper2[0] == '@'){ /* The operand is a register */
		code[ict].word_type.fw.taddress = 5;
		code[ic].type = RW;
		code[ic].word_type.rw.sourcer = 0;
		error=  reg_tar_coding(oper2, code, count_len);
	}
	else if(isalpha(oper2[0])){ /* The operand is a label */
		code[ict].word_type.fw.taddress = 3;
		code[ic].type = MW;
		leb_coding(oper2, code);
	}
	else{ /* Invalid operand */
		fprintf(stderr, "In line number %d, Invalid or missing target operand\n", count_len);
		return ERROR;
	}
	return error;
}

int reg_tar_coding(char* oper, word* code, int count_len)
{
	int reg_num; 
	reg_num = register_correct(oper); /* Sending for a register integrity check */
	if(reg_num != ERROR){ /* Normal register, coding */
		code[ic].word_type.rw.are = 0;
		code[ic].word_type.rw.targetr = reg_num;

		ic++;
	}
	else{ /* Invalid register, error */
		fprintf(stderr, "In line number %d, Invalid register\n", count_len);
		return ERROR;
	}
	return 0;
}

int reg_sour_coding(char* oper, word* code, int count_len){
	int reg_num;
	reg_num = register_correct(oper); /* Sending for a register integrity check */
	if(reg_num != ERROR){
		code[ic].word_type.rw.are = 0; /* Normal register, coding */
		code[ic].word_type.rw.sourcer = reg_num;
		ic++;
	}
	else{ /* Invalid register, error */
		fprintf(stderr, "In line number %d, Invalid register\n", count_len);
		return ERROR;
	}
	return 0;
}

int register_correct (char* reg){
	int i;
	char* regs[] = { /* An array containing the invalid names */
		"@r0", "@r1", "@r2", "@r3", "@r4", "@r5", "@r6", "@r7",
		"@r8", "@r9", "@r10", "@r11" }; 
	for (i = 0; i < 12; i++) { /* The first word is an instruction name */
		if(strcmp(regs[i], reg) == 0){
			return i;
		}
	}
	return ERROR;
}

void leb_coding(char* oper, word* code)
{
	strcpy(code[ic].word_type.mw.name_lab, oper);
	code[ic].word_type.mw.are = 2;
	ic++;

}

int num_coding(char* oper, word* code, int count_len)
{
	int number;
	number = number_correct(oper); /* Sending to check the correctness of a number */
	if(number != ERROR){ /* Correct number, coding */
		code[ic].word_type.mw.are = 0;
		code[ic].word_type.mw.oprand = number;
		ic++;
	}
	else{ /* Invalid number, error */
		fprintf(stderr, "In line number %d, Invalid number\n", count_len);
		return ERROR;
	}
	return 0;
}

int number_correct(char* num)
{	
	int number;
	int i = 0;
	if(num[i] == '-' || num[i] == '+' ){ /* First character, can be - or + or a number */
		i++;
	}
	while(i < strlen(num)){ /* Inserting the number into the string */
		if(isdigit(num[i])){
			i++;
		}
		else{
			return ERROR;
		}	
	}
	number = atoi(num); /* Converting the characters to an integer */
	if (number > MAX_POS_NUM || number < MIN_NEG_NUM){ /* A number with a limit of 10 bits */
		return ERROR;
	}
	return number;
}
