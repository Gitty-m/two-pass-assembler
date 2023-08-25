#include "mcro.h"


int process(FILE* source_File, FILE* extended_file) {
	Mcro* mcro_cuur = NULL; /* Current macro type variable */
	Mcro* mcro_head = NULL; /* Holds the head of the macros type data structure */
	Mcro* mcro_found = NULL; /* will be used to find the relevant macro */
	char line[MAX_LENGTH]; /* will contain the current line */
	char line_temp[MAX_LENGTH]; /* will be used to cut the line for the various tests */
	int flag = 0; /* Flag - Is it inside a macro */
	int flag1 = 0;/* Flag - has content already been inserted into the current macro */
	char* key_word; /* Keyword to be used for tests */
	int eror = 0; /* Flag - Are there errors in the source file */
	int counter = 0; /* The row counter */
	int c;

	mcro_cuur = (Mcro*)calloc(1,sizeof(Mcro)); /* Allocating memory to a macro */
	if (mcro_cuur == NULL) /*If the construction of the place in the memory failed - exit the program*/
	{
		fprintf(stderr, "Memory allocation failed for mcro_cuur\n");
		exit(1);
	}
	mcro_cuur->content_size = MAX_LENGTH + 1;
	mcro_cuur->content_mcro = (char*)calloc(1,mcro_cuur->content_size); /* Starts as an empty string */
	if (mcro_cuur->content_mcro == NULL) /*If the construction of the place in the memory failed - exit the program*/
	{
		fprintf(stderr, "Memory allocation failed for mcro_cuur->content_mcro\n");
		exit(1);
	}
	
	while (fgets(line, MAX_LENGTH, source_File)) { /* Inserting a line into line as long as we haven't reached the end of the file */
		if (mcro_head == NULL) {
			mcro_head = mcro_cuur;
		}
		counter++; 
		if (strchr(line,10) == NULL) { /* Line length - more than 80 characters */
			fprintf(stderr, "Line length %d is incorrect (greater than 80 characters)\n", counter);
			while ((c = fgetc(source_File)) != EOF) { /* Skipping unnecessary characters in a line */
        			if (c == '\n') {
            				break; 
        			}
    			}
			eror = ERROR;
			continue;
		}
		removeLeading_spaces(line); /* Deleting a comment line */
		if(strcmp(line,"\n")== 0){ /* Deleting an empty line */
			continue;
		}

		if(line[0] == ';'){
			continue;
		}
		strcpy(line_temp, line); /* Copy the contents of the line to the temporary line */
		key_word = strtok(line_temp, " "); /* Cutting the first word */
		if (flag == 1) { /* is inside a macro */
			if (strcmp(key_word, "endmcro") == 0) { /* Ending the macro */
				Mcro* mcro_temp = (Mcro*)calloc(1,sizeof(Mcro));
 				if (mcro_temp == NULL) /*If the construction of the place in the memory failed - exit the program*/
				{
					fprintf(stderr, "Memory allocation failed for mcro_temp\n");
					exit(1);
				}
				flag = 0; 
				if (strcmp(line, "endmcro") != 0){ /* There are characters after the macro */
					fprintf(stderr, "Invalid characters in macro termination in line number %d\n", counter);
					eror = 1;
				}
				flag1 = 0; 
				mcro_cuur->next = mcro_temp; /* Create and advance to the next macro within the data structure */
				mcro_cuur = mcro_temp;
			} 
			else { /* The contents of the macro */
				mcro_cuur->content_size += MAX_LENGTH;
				mcro_cuur->content_mcro = (char*)realloc(mcro_cuur->content_mcro, mcro_cuur->content_size);
				if (mcro_cuur->content_mcro == NULL) /*If the construction of the place in the memory failed - exit the program*/
				{
					fprintf(stderr, "Memory allocation failed for mcro_cuur->content_mcro\n");
					exit(1);
				} 
				if (flag1 == 0) { /* Entering the macro content */
					strcpy(mcro_cuur->content_mcro, line);
					strcat(mcro_cuur->content_mcro, "\n");
					flag1 = 1;
				} 
				else { /* Content has already been inserted into the current macro, threading will be performed so as not to lose data */
					strcat(mcro_cuur->content_mcro, line);
					strcat(mcro_cuur->content_mcro, "\n");
				}
			}
		} 
		else { /* outside the macro */		
			if (strcmp(key_word, "mcro") == 0) { /* Macro definition */
				key_word = strtok(NULL, " "); /* Trimming the second word to find the macro name */
				if(is_mcro(key_word, mcro_head) != NULL){/* This macro name has already been defined, macro override */
					fprintf(stderr, "macro trampling  in line number %d\n", counter);
					eror = 1;
				}
				if (strlen(key_word) >= MMAX){
					fprintf(stderr, "Macro name longer than 31 characters %d\n", counter);
					eror = 1;
					continue;
				}
				if(Correct_name(key_word) == 0){ /* Invalid macro name */
					fprintf(stderr, "The macro name is invalid in line number %d\n", counter);
					eror = 1;
				}
				if(Invalid_char(key_word)!=0){ /* Invalid characters after macro definition */
					fprintf(stderr, "Invalid characters in macro definition in line number %d\n", counter);
					eror = 1;
				}
				flag = 1;
				strcpy(mcro_cuur->name_mcro, key_word); /* Enter the name of the current macro */
				continue; /* A definition line is not a call */
			}
			mcro_found = is_mcro(key_word, mcro_head); /* Sending to check if this is a macro call line */

			if ( mcro_found != NULL) { /* Printing the contents of the macro to the expanded file */
				fprintf(extended_file, "%.*s",mcro_found->content_size,mcro_found->content_mcro);
			} 
			else if(strcmp(key_word,mcro_cuur->name_mcro)!=0) { /* Normal line - printing the line to the extended file */
				fprintf(extended_file, "%s\n", line);
			}
		}
	}
	free_macros(mcro_head); /* Freeing the macro memory */
	return eror;
}

int Invalid_char(char* s){
	char* c = NULL;
	int i;
	c = strchr(s, 32); /* Finding a space in a string */
	if (c != NULL){ /* If there is a space check if there are characters after it */
		for (i = 0; c[i] != '\0'; i++) {
			if (!isspace(c[i])) { /* Invalid character found */
				return 1;; 
			}
		}
	}
	return 0;				
}



void removeLeading_spaces(char* line) {
	int i = 0;
	int j;
	char* substring; 

	substring = strstr(line, "\n"); /* Finding the \n character */
	strcpy(substring, "\0"); /* Inserting \0 at the end of the string*/
	while (line[i] != '\0') { /* Finding the first character */
		if (isspace(line[i])){
			i++;
		}
		else {
			break; /* Found the first non-space character */
		}
	}
	if (line[i] == '\0'){
		strcpy(line, "\n");
		return;
	}
	for (j = 0; line[i] != '\0'; i++, j++) {
		line[j] = line[i]; 
	}
	line[j] = '\0'; 
	/*line = &line[i]; */
	
}

Mcro* is_mcro(char* s, Mcro* head) {
	Mcro* current = head; /* Gets the head of the data structure */
	while (current!= NULL) { /* Checking whether the received word is the name of one of the macros in the data structure */
		if (strcmp(current->name_mcro, s) == 0) {
			return current; /* A pointer to the macro whose name matches is returned */
		}
		current = current->next; /* Advance to the next macro */
	}
	return NULL;
}

void free_macros(Mcro* head) {
    Mcro* current = head; /* Gets the head of the data structure */
    Mcro* temp;

    while (current != NULL) { /* Goes through each macro in the data structure and frees the memory */
        temp = current;
        current = current->next;
	free(temp->content_mcro);
        free(temp);
    }
}

