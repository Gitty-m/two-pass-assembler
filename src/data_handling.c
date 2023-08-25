#include "data_handling.h"

int data_handling(word* arr , char* q, int count_l)
{
	char number[MAX_INT]; /* An array that will contain the current number of characters */
	int num = 0; /* will contain the current number as an integer */
	int i = 0, j = 0; /* Temporary variables for loops and index */
	int error = 0;  /* flag for errors */
	while(isspace(q[i])){ /* The character after the prompt name should be a whitespace character, then ignore any whitespace character */
			i++;
		}	
	if (q[i] == '\0') { /* End of line without data */
			fprintf(stderr, "In line number %d, data directive without data\n", count_l);
			return ERROR;
		} 
	while (1) {
		if (q[i] == ',') {  /* If the first character after the directive name is a comma it is an error */
			fprintf(stderr, "In line number %d, invalid comma \n", count_l);
			error = ERROR;
			i++;
			continue;
		} 
		if(isspace(q[i])){ /* The character after the prompt name should be a whitespace character, then ignore any whitespace character */
			i++;
		}		
		else if (isdigit(q[i]) || q[i] == '+' || q[i] == '-') {
			number[j] = q[i]; /* Saving the character */
			j++;
			i++;
			while (isdigit(q[i])) { /* As long as it's the number, the character will be saved */
				number[j] = q[i];
				j++;
				i++;
			}
			number[j] = '\0';
			num = atoi(number); /* Converting the characters to an integer */
			if (num > MAX_POS_DA || num < MIN_NEG_DA){
				fprintf(stderr, "In line number %d, A larger number than the number of available bits \n", count_l);
				error = ERROR;
			}
			arr[dc].word_type.dw.datab = num; /* Saving the number in the data set */
			dc++; /* Advancing the data structure */
			while (isspace(q[i])) {
				i++;
			}

			if (q[i] == '\0') { /* stop at the end of the line */
				break;
			}
			else if (q[i] == ',') { /* When the character is a comma, advance to the next character */
				i++;
			}
			else {  /* No comma found between parameters */
				fprintf(stderr, "In line number %d, missing comma between parameters\n", count_l);
				error = ERROR;
			}
			j = 0; 
		} 
		else if (q[i] == '\0') { /* End of line without data */
			break;
		}
		else { /* An invalid character exists */
			fprintf(stderr, "In line number %d, invalid char '%c' \n", count_l, q[i]);
			error = ERROR;
			i++;
			continue;
		}
	}
	/* Checking that there is no comma after the last parameter */
	while (isspace(q[i]) || q[i] == '\0') {
		i--;
	}
	if (q[i] == ',') {
		fprintf(stderr, "In line number %d, invalid comma at end of line\n", count_l);
		error = ERROR;
	}
	return error;
}

int string_handling (word* arr , char* q, int count_l)
{
	int i = 0; /* Temporary variable for loops and index */
	int  error = 0;  /* flag for errors */
	int open_quotation = 0; /* Flag, lit when opening quotation marks are found */
	int close_quotation = 0; /* Flag, lit when closing quotation marks are found */

	if(!isspace(q[0])){ /* A white character must appear after the instruction name */
		fprintf(stderr, "In line number %d, invalid character instead of a space\n", count_l);
		error = ERROR;
		i++;
	}
	while (isspace(q[i])) { /* As long as it's a white character, legal and will progress */
		i++;	
	}
	if (q[i] == '\0'){ /* If we have reached the end of the line, a string instruction without data */
		fprintf(stderr, "In line number %d,  String directive without data\n", count_l);
		return ERROR;
	}
	if (q[i] == '"'){ /* We found opening quotation marks, if there are characters before the quotation marks 
		it will recognize the opening quotation marks as closing ones, and manage the line accordingly */
		open_quotation = 1;
		i++;		
	}
	while (q[i] != '"' && q[i] != '\0'){ /* Inserting the characters into a data set */
		arr[dc].word_type.dw.datab = q[i];
		i++;
		dc++;
	}
	arr[dc].word_type.dw.datab = '\0'; /* Add '\0' at the end of the string */
	dc++;
	if (q[i] == '"'){ /* Finding the closing quotation marks */
		close_quotation = 1;
		i++;		
	}
	while (q[i] != '\0') { /* Checking whether there are invalid characters after the string */
		if (isspace(q[i])){
			i++;
		}
		else{ 
			fprintf(stderr, "In line number %d, Invalid characters after closing quotation marks\n", count_l);
			error = ERROR;
			break;
		}

	}
	if (open_quotation == 0 ){ /* No opening quotes found */
		fprintf(stderr, "In line number %d, Missing quotes at the beginning of the string\n", count_l);
		error = ERROR;
	}
	if (close_quotation == 0){ /* No closing quotes found */
		fprintf(stderr, "In line number %d, Missing quotes at the end of the string\n", count_l);
		error = ERROR;
	}
	return error;
}

int entry_handling(char* q, labels_ex_en* llabel, int count_l)
{
	labels_ex_en* templl = NULL; /* A pointer of type labels_ex_en to test and build a new member */
	int i = 0 , j = 0; /* indexes */
	int error = 0; /* flag for errors */
	char la[LMAX]; /* An array that will contain the name of the current label */
	if(q[i] == ','){ /* Comma after the instruction name - error */
		fprintf(stderr, "In line number %d, invalid comma \n", count_l);
		error = ERROR;
		i++;
	}
	while (isspace(q[i])) { /* As long as it's a white character, legal and will progress */
		i++;	
	}	
	if (q[i] == '\0') { /* End of line without data */
			fprintf(stderr, "In line number %d, entry directive without label\n", count_l);
			return ERROR;
		} 
	while (!isspace(q[i]) && q[i] != '\0' && j < LMAX){ /* Inserting the name of the label into the array la */
		la[j] = q[i];
		i++;
		j++;
	}
	if (j >= LMAX){
		fprintf(stderr, "In line number %d, Label name longer than 31 characters\n", count_l);
		return ERROR;
	}
	la[j] = '\0';
	if(Correct_name(la)){ /* Checking the legality of the label name */
		templl = find_llable(llabel, la); 
		if (strcmp(templl->name, la) == 0){ /* The name of the label in the returned pointer is the same as the current one - a double entry definition*/
			if(templl-> ex_or_en == 0){
				fprintf(stderr, "In line number %d, Label has already been defined as external\n", count_l);
				error = ERROR;
			}
			else{
				fprintf(stderr, "Warning: In line number %d, double label guideline\n", count_l);
			}
		}
		else{ /* No label with the same name as the current one was found - inserting the name of the label into the empty member */
			strcpy(templl->name, la);
			templl->ex_or_en = 1;
			templl->namber_line = count_l;
		}
	}
	else{ /* The label name is invalid */
		fprintf(stderr, "In line number %d, Invalid label\n", count_l);
		error = ERROR;
	}
	while(q[i] != '\0'){ /* As long as it's a white character, legal and will progress */
		if(isspace(q[i])){
			i++;
		}
		else{/* Only one label is allowed in the "entry" command */
			fprintf(stderr, "In line number %d, Invalid characters- Only one label is allowed in the 'entry' prompt\n", count_l);
			error = ERROR;
			break;
		}
	}
	return error;
}

int extern_handling(char* q, labels_ex_en* llabel, int count_l)
{
	labels_ex_en* templle = NULL; /* A pointer of type labels_ex_en to test and build a new member */
	int i = 0 , j = 0; /* indexes */
	int error = 0; /* flag for errors */
	char lae[LMAX]; /* An array that will contain the name of the current label */
	if(q[i] == ','){ /* Comma after the instruction name - error */
		fprintf(stderr, "In line number %d, invalid comma \n", count_l);
		error = ERROR;
		i++;
	}
	while (isspace(q[i])) { /* As long as it's a white character, legal and will progress */
		i++;	
	}	
	if (q[i] == '\0') { /* End of line without data */
			fprintf(stderr, "In line number %d, extern directive without label\n", count_l);
			return ERROR;
		} 
	while (!isspace(q[i]) && q[i] != '\0' && j < LMAX){ /* Inserting the name of the label into the array la */
		lae[j] = q[i];
		i++;
		j++;
	}
	if (j >= LMAX){
		fprintf(stderr, "In line number %d, Label name longer than 31 characters\n", count_l);
		return ERROR;
	}
	lae[j] = '\0';
	if(Correct_name(lae)){ /* Checking the legality of the label name */
		templle = find_llable(llabel, lae); 
		if (strcmp(templle->name, lae) == 0){ /* The name of the label in the returned pointer is the same as the current one - a double entry definition*/
			if(templle-> ex_or_en == 1){
				fprintf(stderr, "In line number %d, Label has already been defined as entry\n", count_l);
				error = ERROR;
			}
			else{
				fprintf(stderr, "Warning: In line number %d, double label guideline\n", count_l);
			}
		}
		else{ /* No label with the same name as the current one was found - inserting the name of the label into the empty member */
			strcpy(templle->name, lae);
			templle->ex_or_en = 0;
			templle->namber_line = count_l;
		}
	}
	else{ /* The label name is invalid */
		fprintf(stderr, "In line number %d, Invalid label\n", count_l);
		error = ERROR;
	}
	while(q[i] != '\0'){ /* As long as it's a white character, legal and will progress */
		if(isspace(q[i])){
			i++;
		}
		else{/* Only one label is allowed in the "extern" command */
			fprintf(stderr, "In line number %d, Invalid characters- Only one label is allowed in the 'extern' prompt\n", count_l);
			error = ERROR;
			break;
		}
	}
	return error;
}

labels_ex_en* find_llable(labels_ex_en* headll, char* la){
	labels_ex_en* currlle = headll; /* A pointer to the current member, initially a pointer to the top of the list */ 
	labels_ex_en* templle;
	labels_ex_en* last;
	while (currlle != NULL) { /* As long as it is not the last element in the list */
		if (strcmp(currlle->name, la) == 0) { /* If the name is the same as the received name return points to it, if not progressed */
			return currlle; 
		}
		
		last = currlle;
		currlle = currlle->next; 
	}
	
	templle = (labels_ex_en*)calloc(1,sizeof(labels_ex_en));
	if (templle == NULL) /*If the construction of the place in the memory failed - exit the program*/
	{
		fprintf(stderr, "Memory allocation failed for label\n");
		exit(1);
	}
	last->next = templle;
	return templle;
}

int Correct_name(char* name) {
	int i;
	int num; 
	char* invalid_names[] = { /* An array containing the invalid names */
		"@r1", "@r2", "@r3", "@r4", "@r5", "@r6", "@r7", "@r0",
		"mov", "cmp", "add", "sub", "not", "clr", "lea", "inc",
		"dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop",
		".data", ".string", ".entry", ".extern"
	}; 
	if (!name || !isalpha(name[0])) { /* Checking the first character, is it a letter */
		return 0;  
	}
	for (i = 1; name[i] != '\0'; i++) { /* Checking the rest of the characters is it a letter or a number */
		if (!isalnum(name[i])) {
			return 0;  
		}
	}
	num = sizeof(invalid_names) / sizeof(invalid_names[0]); /* Finding the number of elements in an array */
	for (i = 0; i < num; i++) { /* Checking whether the name is equal to one of the members of the array */
		if (strcmp(name, invalid_names[i]) == 0) { 
			return 0;  /* Invalid name */
		}
	}
	return 1;  /* The name is correct */
}


