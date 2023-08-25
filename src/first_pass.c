#include "first_pass.h"

int first_pass(FILE* am_file, word* code, word* data, labels* label, labels_ex_en* llabel)
{
	char line[MAX_LENGTH]; /* will contain the current line */
	char* p = line; /* pointer to the beginning of the line */
	char* q = p; /* A pointer to be used for tests */
	int i; /* A temporary variable will be used for loops */
	int count_lines = 0; /* The row counter */
	int count_word; /* Counts characters in a word */
	char first_word[LMAX]=""; /* The first word in each line */
	int error = 0, eror = 0; /* flags for errors */
	int opc; /* will be used to hold the current opcode */
	
	while (fgets(line, MAX_LENGTH, am_file) != NULL){
		count_lines++; /* advancing the row counter */
		count_word = 0;
		for (i = 0; p[i] && p[i] != ' ' && p[i] != '\t' && p[i] != ',' && p[i] != '\n' && p[i]!= ':'; i++) { /* Counting characters in the first word */
			count_word++; 
		}
		if (count_word >= LMAX){ /* Label name longer than 31 characters */
			fprintf(stderr, "In line number %d, Incorrect instruction name or invalid label\n", count_lines);
			error = 1;
			continue;
		}
		for(i = 0; i <=count_word; i++){ /* Finding the first word */
			first_word[i] = p[i];
		}
		
		first_word[count_word+1] = '\0'; /* Adding 0\ to the end of the string */
		if(p[count_word] == ':'){ /* The first word is a label */
			eror = labl(p, first_word, label, count_lines, llabel, code, data);
			if(eror == ERROR){ /* error is found in the line */
				error = 1;
			}
			continue;
		}
		first_word[count_word] = '\0'; /* Adding 0\ to the end of the string */
		q += strlen(first_word); /* Advancing the pointer after the first word */
		if(p[0] == '.'){ /* The first word is guidance */
			eror = directive(data, p, first_word, count_lines, llabel);
			if(eror == ERROR){ /* error is found in the line */
				error = 1;
			}
			continue;

		}
		opc = find_instructions(first_word);
		if (opc != ERROR){ /* The first word is instruction */
			eror = instruction(p, code, count_lines, opc);
			if(eror == ERROR){ /* error is found in the line */
				error = 1;
			}
			continue;
		}
		else{ /* Incorrect word */
			fprintf(stderr, "In line number %d, Incorrect instruction name or invalid label\n", count_lines);
			error = 1;
		}
	}
	return error;
}

int labl (char* p, char* namel, labels* label, int count_len, labels_ex_en* llabel, word* code, word* data)
{
	char* q = p;
	int i = 0, j = 0; /* indexes */
	int error = 0, eror = 0; /* flags for errors */
	char namela[LMAX]; /* The label name without dots */
	char type[MAX_TYPE]; /* A string that will contain the first word after the label (sentence type, guidance or instruction) */
	labels* templ = NULL; /* A pointer of type labels to test and build a new member */
	int opc; /* Instruction number - opcode */
	strcpy(namela, namel); 
	namela[strlen(namel)-1] = '\0'; /* Downloading the colon */
	if(!Correct_name(namela)){ /* Checking the legality of the label name */
		fprintf(stderr, "In line number %d, Invalid label\n", count_len);
		error = ERROR;
	}
	templ = find_lable(label, namela); /* The function will return a pointer to an existing or new member */

	if(strcmp(templ->name, namela) == 0){ /* the label name in the returned pointer is the same as the current one - double definition */
		fprintf(stderr, "In line number %d, Double label definition\n", count_len);
		return  ERROR;
	}
	if (q[0] == '.'){ /* A white character must appear between the two dots of the label and the guide point */
		fprintf(stderr, "In line number %d, A white character is missing between the colons of the label and the guide point\n", count_len);
		error = ERROR;
	}
	q += strlen(namel); /* Advancing the pointer to continue the sentence after the label */
	while (isspace(q[i])) { /* As long as it's a white character, legal and will progress */
		q++;
	}

	if (q[i] == '\0'){ /* End of line without data */
		fprintf(stderr, "In line number %d, Setting a label without content\n", count_len);
		return ERROR;
	}

	while (!isspace(q[i])){ /* Inserting the command or prompt into a string */
		type[j] = q[i];
		j++;
		i++;
	}
	type[j] = '\0';

	opc = find_instructions(type); /* Finding the opcode */
	if ((strcmp(type, ".entry") == 0) || (strcmp(type, ".extern")== 0)){ /* These labels should be ignored */
		fprintf(stderr, "Warning: In line number %d, label before entry or extern directive\n", count_len);
		return error;
	}
	else if ((strcmp(type, ".data") == 0 ) || (strcmp(type, ".string") == 0)) { /* Label of the directive sentence */
		strcpy(templ->name, namela); /* Entering the name of the label in the list of labels */
		templ->address = dc; /* Address update */
		templ->co_or_da = 0;
		eror = directive(data, q, type, count_len, llabel); /* sending the continuation of the sentence to the guidance function */
		if(eror == ERROR){  /* Errors were detected later in the sentence */
			error = ERROR;
		}
	}
	else if(opc!= ERROR){ /* A label of a teaching sentence */
		strcpy(templ->name, namela); /* Entering the name of the label in the list of labels */
		templ->address = ic;  /* Address update */
		templ->co_or_da = 1;
		eror = instruction(q, code, count_len, opc); /* sending the continuation of the sentence to the instruction handling function */
		if(eror == ERROR){ /* Errors were detected later in the sentence */
			error = ERROR;
		}
	}
	else { /* The word after the label is incorrect */
		fprintf(stderr, "In line number %d, Invalid command or instruction \n", count_len);
		error = ERROR;
	}
	return error;
}

labels* find_lable(labels* label, char* la)
{
	labels* currl = label; /* A pointer to the current member, initially a pointer to the top of the list */ 
	labels* templa;
	labels* last; /* Pointer to the last element in the list */
	while (currl != NULL) { /* As long as it is not the last element in the list */
		if (strcmp(currl->name, la) == 0) { /* If the name is the same as the received name return points to it, if not progressed */
			return currl; 
		}
		last = currl;
		currl = currl->next; 
	}
	 /* No label found, building a new member at the end of the list */
	templa = (labels*)calloc(1,sizeof(labels));
	if (templa == NULL) /*If the construction of the place in the memory failed - exit the program*/
	{
		fprintf(stderr, "Memory allocation failed for label\n");
		exit(1);
	}
	last->next = templa;
	return templa;
}

int directive (word* data, char* p, char* type_directive, int count_len, labels_ex_en* llabel)
{
	char* q = p;
	int error = 0; /* flag for errors */
	q += strlen(type_directive); /* Advancing the pointer after the prompt word */

	if (strcmp(type_directive, ".data") == 0){ /* The directive is data */
		error = data_handling(data, q, count_len); /* Sending to the data handling function */
	}
	else if (strcmp(type_directive, ".string") == 0){ /* The directive is string */
		error = string_handling(data, q, count_len); /* Sending to the string handling function */
	}
	else if (strcmp(type_directive, ".entry") == 0){/* The directive is entry */
		error = entry_handling(q, llabel, count_len); /* Sending to the entry handling function */
	}
	else if (strcmp(type_directive, ".extern") == 0){ /* The directive is extern */
		error = extern_handling(q, llabel, count_len); /* Sending to the extern handling function */
	}
	else{ /* The directive is invalid */
		fprintf(stderr, "In line number %d, The directive is invalid \n", count_len);
		error = ERROR;
	}
	return error;	
}

int instruction (char* p, word* code, int count_len, int op)
{
	int error = 0; /* flag for errors */
	int i = 0, j = 0; /* indexes */
	char* q = p;
	char oper1[LMAX]; /* will hold the first operand if present */
	char oper2[LMAX]; /* will hold the second operand if present */
	char* instruct[] = { /* An array containing the invalid names */
		"mov", "cmp", "add", "sub", "not", "clr", "lea", "inc",
		"dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop",
	};
	q+= strlen(instruct[op]); /* Advancing the pointer after the instruction word*/
	while (isspace(q[0])) { /* As long as it's a white character, legal and will progress */
		q++;
	}
	if (q[0] == ','){ /* Illegal comma after instruction name */
		fprintf(stderr, "In line number %d, Illegal comma after instruction name\n", count_len);
		return ERROR;
	}
	if (op == RTS || op == STOP){ /* If the instruction is without operands it is one of these instructions */
		zero_operands_same(code, op); /* Sending for coding */
		while (q[i]!= '\0') { /* Checking whether there are additional characters in the line - if so, an error */
			if (!isspace(q[i])){
				fprintf(stderr, "In line number %d, Invalid character or operand\n", count_len);
				return ERROR;
			}
			i++;
		}
		return 0;
	}
	while (isspace(q[i])) { /* As long as it's a white character, legal and will progress */
		i++;
	}
	if(q[i] == '\0'){ /* Now the following instructions must have at least one operand */
		fprintf(stderr, "In line number %d, missing operand\n", count_len);
		return ERROR;
	}
	while(q[i] != ',' && !isspace(q[i]) && q[i] != '\0') /* Inserting the operand into the designated string */
	{
		oper1[j] = q[i];
		i++;
		j++;
	}

	oper1[j] = '\0';
	if (op == NOT || op == CLR || op == INC || op == DEC || op == JMP || op == BNE || op == RED || op == JSR){ /* All these instructions have one operand of the same types*/
		error = One_operand_same(oper1, code, count_len, op); /* sends to check operand integrity and coding for coding */
		while (q[i]!= '\0') { /* Checking whether there are additional characters in the line - if so, an error */
			if (!isspace(q[i])){
				fprintf(stderr, "In line number %d, Invalid character or operand\n", count_len);
				return ERROR;
			}
			i++;
		}
		return error;
	}
	else if (op == PRN){
		error = prn_function(oper1, code, count_len, op); /* sends to check operand integrity and coding for coding */
		while (q[i]!= '\0') { /* Checking whether there are additional characters in the line - if so, an error */
			if (!isspace(q[i])){ 
				fprintf(stderr, "In line number %d, Invalid character or operand\n", count_len);
				return ERROR;
			}
			i++;
		}
		return error;
	}
	while (isspace(q[i])) { /* As long as it's a white character, legal and will progress */
		i++;
	}

	if(q[i] != ','){ /* A comma is missing between the 2 operands */
		fprintf(stderr, "In line number %d, missing comma\n", count_len);
		return ERROR;
	}
	if(q[i] == '\0'){ /* Now the following instructions must have 2 operands */
		fprintf(stderr, "In line number %d, missing operand\n", count_len);
		return ERROR;
	}
	i++;
	while (isspace(q[i])) { /* As long as it's a white character, legal and will progress */
		i++;
	}
	j = 0;
	while(q[i] != ',' && !isspace(q[i]) && q[i] != '\0') /* Inserting the operand into the designated string */
	{
		oper2[j] = q[i];
		i++;
		j++;
	}
	oper2[j] = '\0';
	if (op == MOV || op == ADD || op == SUB){ /* All these instructions have 2 operands of the same types */
		error = Two_operand_same(oper1, oper2, code, count_len, op); /* sends to check operand integrity and coding for coding */
		while (q[i]!= '\0') { /* Checking whether there are additional characters in the line - if so, an error */
			if (!isspace(q[i])){
				fprintf(stderr, "In line number %d, Invalid character or operand\n", count_len);
				return ERROR;
			}
			i++;
		}
		return error;
	}
	else if (op == CMP){
		error = cmp_function(oper1, oper2, code, count_len, op); /* sends to check operand integrity and coding for coding */
		while (q[i]!= '\0') { /* Checking whether there are additional characters in the line - if so, an error */
			if (!isspace(q[i])){
				fprintf(stderr, "In line number %d, Invalid character or operand\n", count_len);
				return ERROR;
			}
			i++;
		}
		return error;
	}
	else if (op == LEA){
		error = lea_function(oper1, oper2, code, count_len, op); /* sends to check operand integrity and coding for coding */
		while (q[i]!= '\0') {  /* Checking whether there are additional characters in the line - if so, an error */
			if (!isspace(q[i])){
				fprintf(stderr, "In line number %d, Invalid character or operand\n", count_len);
				return ERROR;
			}
			i++;
		}
		return error;
	}
	return error;
}

int find_instructions (char* firstwo)
{
	int i;
	char* instruct[] = { /* An array containing the invalid names */
		"mov", "cmp", "add", "sub", "not", "clr", "lea", "inc",
		"dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop",
	}; 
	for (i = 0; i < 16; i++) { /* The first word is an instruction name */
		if(strcmp(instruct[i], firstwo) == 0){
			return i;
		}
	}
	return ERROR;
}

