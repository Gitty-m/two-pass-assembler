#include "file_handling.h"
#include "assembler.h"
#include <stdlib.h>


int ic = 0;
int dc = 0;

int main(int argc, char* argv[])
{

	int i; /* The action table */
	char* am_file_name; /* Pointer to the file namev */
	int error, er = 0; /* flag for errors */
	word data[MAX_MEMORY];  /*The data table */
	word code[MAX_MEMORY];  /*The code table */
	labels* label = NULL; /* A pointer to the data structure of the labels */
	labels_ex_en* llabel = NULL; /* Pointer to the data structure of the entry and extern labels */
	
	if (argc < 2) { /* Checking whether a file has been inserted */
		printf("No source file inserted\n");
		return 1;
	}

	for (i = 1; i < argc; i++) { /*For each source file adds the .as extension and sends to the function that handles the file*/
		char* file_name;
		ic = 0;
		dc = 0;
		er = 0; /* Errors in one file do not affect the next */
		label = (labels*)calloc(1,sizeof(labels)); /* Allocating memory to a label */
		if ((label) == NULL) /*If the construction of the place in the memory failed - exit the program*/
		{
			fprintf(stderr, "Memory allocation failed for label\n");
			exit(1);
		}
		llabel = (labels_ex_en*)calloc(1,sizeof(labels_ex_en)); /* Allocating memory to a label */
		if (llabel == NULL) /*If the construction of the place in the memory failed - exit the program*/
		{
			fprintf(stderr, "Memory allocation failed for llabel\n");
			exit(1);
		}
		llabel->ex_or_en = -1;
		file_name = concat_and_alloc(argv[i], ".as");
		am_file_name = file_mcro(file_name, &er);/* Sending to the macro file handling function */
		if (am_file_name == NULL){ /* Errors were detected in the pre-assembler phase */
			free(am_file_name);				
			continue;
		}
		error = file_am(am_file_name, code, data, label, llabel); /* Placenta for the first pass file handling function (opening for reading) */
		if (error == ERROR){ /* Errors detected on first pass */
			er = ERROR;
		}

		files_sec(argv[i], code, data, label, llabel, er); /* Sending to the second pass output file handling function */
		/* Release the label tables */
		free_e_labels(llabel);
		free_labels(label);
		free(am_file_name);
		free(file_name);			
	}
	return 0;
}

void free_labels(labels* head)
{
	labels* currente = head; 
	labels* tempe;
	while (currente != NULL) { /* As long as we haven't reached the end of the list, go ahead and free the memory */ 
		tempe = currente;
		currente = currente->next;
		free(tempe);
	}
}

void free_e_labels(labels_ex_en* head)
{
	labels_ex_en* currente = head; 
	labels_ex_en* tempe;
	while (currente != NULL) { /* As long as we haven't reached the end of the list, go ahead and free the memory */
		tempe = currente;
		currente = currente->next;
		free(tempe);
	}
}

