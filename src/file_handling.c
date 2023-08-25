#include "file_handling.h"


char* file_mcro(char* file_pointer, int* er) 
{
	FILE* source_File;           /* A pointer to the source file */
	FILE* extended_file;         /* A pointer to the extended file */
	char* extended_file_name = NULL; /* The name of the extended file */
	int file_pointer_length = strlen(file_pointer); /* The length of the source file name */
	int x;
	/*Allocate memory for the extended_file_name*/
	extended_file_name = (char*)malloc(file_pointer_length + 4);  /*+4 for ".am" and the null-terminator */
	if (extended_file_name == NULL) {
		fprintf(stderr, "Memory allocation failed for extended_file_name\n");
		exit(1);
	}

	source_File = fopen(file_pointer, "r"); /* Opening the source file for reading */
	if (source_File == NULL) { /* Checking the success of opening the file */
		fprintf(stderr, "The file cannot be opened for reading\n");
		return NULL;
	}

	sprintf(extended_file_name, "%.*s.am", file_pointer_length - 3, file_pointer); /* Change the suffix */

	extended_file = fopen(extended_file_name, "w"); /* Opening the extended file for writing */
	if (extended_file == NULL) { /* Checking the success of opening the file */
		fprintf(stderr, "The new file cannot be created\n");
		return NULL;
	}

	x = process(source_File, extended_file);

	/* Closing the files */
	fclose(source_File);
	fclose(extended_file);

	if (x == ERROR) /* There is a long line in the file with a maximum length of 80 */
	{
		*er = ERROR;
	}
	if(x == 1){ /* If an error is found in the macro file, the error is printed and the extended file is deleted */
		fprintf(stderr, "The macro retirement file (am.) is not created\n");
		remove(extended_file_name);
		return NULL;
	}
	return extended_file_name;
}

int file_am(char* am_name, word* code, word* data, labels* label, labels_ex_en* llabel)
{
	FILE* am_file;
	int x;
	
	am_file = fopen(am_name, "r"); /* Opening the extended file am for reading */
	if (am_file == NULL) { /* Checking the success of opening the file */
		fprintf(stderr, "The new file cannot be created\n");
		return 1;
	}
	x = first_pass(am_file, code, data, label, llabel); 
	if(x!=0){ /* If errors were detected in the file - the program will not continue to the second pass and output files will not be created. */
		fprintf(stderr, "Errors detected on first pass, output files not generated\n");
		return ERROR;
	}
	fclose(am_file);
	return 0;
}

void files_sec (char* namef,  word* code, word* data, labels* label, labels_ex_en* llabel, int error)
{
	int e1; /* flag, setting macros as 'entry' */
	int e2;  /* flag, setting macros as 'extern' */
	int eror = error; /* flag for errors */ 
	FILE* ob_file;  /* A pointer to the object file */
	FILE* ext_file;  /* A pointer to the externals file */
	FILE* ent_file; /* A pointer to the entries file */
	char* ob_file_name = NULL;  /* The name of the object file */
	char* ext_file_name = NULL;  /* The name of the externals file */ 
	char* ent_file_name = NULL; /* The name of the entries file */
	ob_file_name = concat_and_alloc(namef, ".ob"); 
	ob_file = fopen(ob_file_name, "w"); /* Opening the extended file for writing */
	if (ob_file == NULL) {  /* Checking the success of opening the file */
		fprintf(stderr, "The new file cannot be created\n");
		return;
	}
	ext_file_name = concat_and_alloc(namef, ".ext");
	ext_file = fopen(ext_file_name, "w"); /* Opening the extended file for writing */
	if (ext_file == NULL) { /* Checking the success of opening the file */
		fprintf(stderr, "The new file cannot be created\n");
		return;
	}
	ent_file_name = concat_and_alloc(namef, ".ent"); 
	ent_file = fopen(ent_file_name, "w"); /* Opening the extended file for writing */
	if (ent_file == NULL) { /* Checking the success of opening the file */
		fprintf(stderr, "The new file cannot be created\n");
		return;
	}
	error = second_pass(ob_file, ext_file, ent_file, code, data,  label, llabel, &e1, &e2);
	
	fclose(ob_file);
	fclose(ext_file);
	fclose(ent_file);
	if (error == ERROR || eror == ERROR){ /* Errors were detected on the first or second pass */
		fprintf(stderr, "Errors were detected, no output files were produced\n");
		remove(ob_file_name);
		remove(ext_file_name);
		remove(ent_file_name);
	}
	else{
		if(e1 == ERROR){ /* There are no labels defined as 'entry' deleting the .ent file */
			remove(ent_file_name);
		}
		if(e2 == ERROR){ /* There are no labels defined as 'extern' deleting the .ext file */
			remove(ext_file_name);
		}
	}
	free(ob_file_name);
	free(ext_file_name);
	free(ent_file_name);
}

