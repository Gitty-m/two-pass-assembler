#include "second_pass.h"

int second_pass(FILE* ob_file, FILE* ext_file , FILE* ent_file, word* code, word* data, labels* label, labels_ex_en* llabel, int* e1, int* e2)
{
	labels* head = label; /* Points to the top of the list of labels */
	int error = 0; /* flag for errors */
	int f, c; /* Variables for receiving data from functions */
	int i; /* index */
	int address; /* will contain the address of the current label */
	int count_ex = 0; /* Counts the number of labels defined as 'extern' */
	int count_en = 0; /* Counts the number of labels defined as 'entry' */
	int flag_stop =0; /* A flag to test the stop command */
	while (label != NULL) {  /* Adding 100 to the label address in the code, and IC to the data labels */
		label->address += BEGIN_MEM;
		if (label->co_or_da == 0){
			label->address += ic;
		}
    		label = label->next;
	}
    	llabel = llabel->next;
	while (llabel != NULL) { /* Checking the integrity of labels defined as 'entry' or 'extern' */
		if(llabel->ex_or_en == 1){ /* If the label is defined as 'entry' */
			f = find_ent(head, llabel->name); 
			if(f == ERROR){ /* A label was declared as 'entry' but was not defined in the file */
				fprintf(stderr, "In line number %d, A label is declared as entry but has not been defined in the file\n", llabel->namber_line);
				error = ERROR;
			}
			else{
				count_en++; 
				fprintf(ent_file, "%s %d\n", llabel->name, f); /* Printing to a file the name of the label and its definition address */	
			}
		}
		else{ /* If the label is defined as 'extern' */
			c = find_ext(ext_file, code, llabel->name);
			if(c == ERROR){ /* A label was declared as 'extern' but was not used*/
				fprintf(stderr, "warning: In line number %d, A label is declared as a 'extern' but is not used\n", llabel->namber_line);
			}
			else{
				count_ex++;
			}

		}
    		llabel = llabel->next;
	}
	if (count_en == 0){ /* There are no labels declared as 'entry' */
		*e1 = ERROR;
	}	
	if (count_ex == 0){ /* There are no labels declared as 'extern' */
		*e2 = ERROR;
	}
	if (ic + dc > MAX_MEM){ /* Exceeding the processor memory limits - 1024 */
		fprintf(stderr, "Exceeding the memory limits\n");
		error = ERROR;
	}
	fprintf(ob_file, "%d %d\n", ic, dc); /* Print ic and dc to the output file */	
	for( i = 0; i < ic; i++){ /* Go through the code array, sort by word type, send for base 64 encoding and save to file */
		if(code[i].type == FW){/* The word type is fw */
			if(code[i].word_type.fw.opcode == 15){ /* Searching for whether the stop command exists */
				flag_stop =1; 
			}
			fw_Coding(ob_file, code[i].word_type.fw.are, code[i].word_type.fw.taddress, code[i].word_type.fw.opcode, code[i].word_type.fw.saddress);
		}
		if(code[i].type == MW){ /* The word type is mw */
			if(code[i].word_type.mw.are == 1){ /* External label */
				code[i].word_type.mw.oprand = 0;
			}
			if(code[i].word_type.mw.are == 2){ /* Internal label */
				address = find_ent(head, code[i].word_type.mw.name_lab);
				if (address == ERROR){ /* Label not defined */
					fprintf(stderr, "the label %s Undefined or invalid label\n", code[i].word_type.mw.name_lab);
					error = ERROR;
					continue;
				}
				else{
					code[i].word_type.mw.oprand = address;
				}
			}
			mw_Coding(ob_file, code[i].word_type.mw.are, code[i].word_type.mw.oprand);
		}
		if(code[i].type == RW){/* The word type is rw */
			rw_Coding(ob_file, code[i].word_type.rw.are, code[i].word_type.rw.targetr, code[i].word_type.rw.sourcer);
		}
	}
	if (flag_stop == 0){ /* Stop command not found */
		fprintf(stderr, "End of file without stop command\n");
		error = ERROR;
	}
	else{ /* Found the stop command but not at the end of the code */
		if(code[ic-1].word_type.fw.opcode != 15){		
			fprintf(stderr, "There are instructions after the stop command\n");
			error = ERROR;
		}
	}
	for( i = 0; i < dc; i++){ /* Go over the dataset to print in a file*/
		dw_Coding(ob_file, data[i].word_type.dw.datab);
	}
	return error;
}

int find_ent(labels* label, char* lname)
{
	while (label != NULL) { 
		if (strcmp(label->name, lname) == 0 && lname != NULL){ /* the label name is the same as the current label name */
			return label->address;
		}
    		label = label->next;
	}
	return ERROR; /* Label not found - not defined */
}

int find_ext(FILE* ext_file ,word* code, char* lname)
{
	int eror = ERROR;
	int i = 0;
	while ( i < ic){ /* Go over the code table */
		if(code[i].type == MW){
			if(code[i].word_type.mw.are == 2){ /* The word is a label */
				if (strcmp(code[i].word_type.mw.name_lab, lname) == 0 && lname != NULL){ /* the label name is the same as the current label name*/
					fprintf(ext_file, "%s %d\n", lname, (i + BEGIN_MEM)); /* Printing the label and addressing its use to the output file */
					code[i].word_type.mw.are = 1; /*  The label is external */
					eror = 0;
				}
			}
		}
		i++;
	}
	return eror;
}

void fw_Coding(FILE* ob_file, unsigned int are, unsigned int taddress, unsigned int opcode, unsigned int saddress)
{
	unsigned char bits[12]; /* An array to hold the row encoding in binary */
	char base64[2]; /* An array to hold the line coding in base 64 */
	/* Inserting the word data into a binary array */
	bits[0] = (saddress >> 2) & 0x01;
	bits[1] = (saddress >> 1) & 0x01;
	bits[2] = saddress & 0x01; 
	bits[3] = (opcode >> 3) & 0x01; 
	bits[4] = (opcode >> 2) & 0x01; 
	bits[5] = (opcode >> 1) & 0x01;
	bits[6] = opcode & 0x01;
	bits[7] = (taddress >> 2) & 0x01;
	bits[8] = (taddress >> 1) & 0x01;
	bits[9] = taddress & 0x01;
	bits[10] = (are >> 1) & 0x01;
	bits[11] = are & 0x01;

	/* Convert to base 64 */
    	base64[0] = base64_encode((bits[0] << 5) | (bits[1] << 4) | (bits[2] << 3) | (bits[3] << 2) | (bits[4] << 1) | bits[5]);
    	base64[1] = base64_encode((bits[6] << 5) | (bits[7] << 4) | (bits[8] << 3) | (bits[9] << 2) | (bits[10] << 1) | bits[11]);
	fprintf(ob_file, "%c%c\n", base64[0], base64[1]); /* Print the line to the output file */	

}

void mw_Coding(FILE* ob_file, unsigned int are, unsigned int oprand)
{
	unsigned char bits[12]; /* An array to hold the row encoding in binary */
	char base64[2]; /* An array to hold the line coding in base 64 */
	/* Inserting the word data into a binary array */
	bits[0] = (oprand >> 9) & 0x01;
	bits[1] = (oprand >> 8) & 0x01;
	bits[2] = (oprand >> 7) & 0x01;
	bits[3] = (oprand >> 6) & 0x01; 
	bits[4] = (oprand >> 5) & 0x01; 
	bits[5] = (oprand >> 4) & 0x01;
	bits[6] = (oprand >> 3) & 0x01;
	bits[7] = (oprand >> 2) & 0x01;
	bits[8] = (oprand >> 1) & 0x01;
	bits[9] = oprand & 0x01;
	bits[10] = (are >> 1) & 0x01;
	bits[11] = are & 0x01;

	/* Convert to base 64 */
    	base64[0] = base64_encode((bits[0] << 5) | (bits[1] << 4) | (bits[2] << 3) | (bits[3] << 2) | (bits[4] << 1) | bits[5]);
    	base64[1] = base64_encode((bits[6] << 5) | (bits[7] << 4) | (bits[8] << 3) | (bits[9] << 2) | (bits[10] << 1) | bits[11]);
	fprintf(ob_file, "%c%c\n", base64[0], base64[1]);	

}

void rw_Coding(FILE* ob_file, unsigned int are, unsigned int targetr, unsigned int sourcer)
{
	unsigned char bits[12]; /* An array to hold the row encoding in binary */
	char base64[2]; /* An array to hold the line coding in base 64 */
	/* Inserting the word data into a binary array */
	bits[0] = (sourcer >> 4) & 0x01;
	bits[1] = (sourcer >> 3) & 0x01;
	bits[2] = (sourcer >> 2) & 0x01;
	bits[3] = (sourcer >> 1) & 0x01; 
	bits[4] = sourcer & 0x01; 
	bits[5] = (targetr >> 4) & 0x01;
	bits[6] = (targetr >> 3) & 0x01;
	bits[7] = (targetr >> 2) & 0x01;
	bits[8] = (targetr >> 1) & 0x01;
	bits[9] = targetr & 0x01;
	bits[10] = (are >> 1) & 0x01;
	bits[11] = are & 0x01;

	/* Convert to base 64 */
    	base64[0] = base64_encode((bits[0] << 5) | (bits[1] << 4) | (bits[2] << 3) | (bits[3] << 2) | (bits[4] << 1) | bits[5]);
    	base64[1] = base64_encode((bits[6] << 5) | (bits[7] << 4) | (bits[8] << 3) | (bits[9] << 2) | (bits[10] << 1) | bits[11]);
	fprintf(ob_file, "%c%c\n", base64[0], base64[1]);	
}

void dw_Coding(FILE* ob_file, unsigned int datab)
{
	unsigned char bits[12]; /* An array to hold the row encoding in binary */
	char base64[2]; /* An array to hold the line coding in base 64 */
	/* Inserting the word data into a binary array */
	bits[0] = (datab >> 11) & 0x01;
	bits[1] = (datab >> 10) & 0x01;
	bits[2] = (datab >> 9) & 0x01;
	bits[3] = (datab >> 8) & 0x01; 
	bits[4] = (datab >> 7) & 0x01;  
	bits[5] = (datab >> 6) & 0x01;
	bits[6] = (datab >> 5) & 0x01;
	bits[7] = (datab >> 4) & 0x01;
	bits[8] = (datab >> 3) & 0x01;
	bits[9] = (datab >> 2) & 0x01;
	bits[10] = (datab >> 1) & 0x01;
	bits[11] = datab & 0x01;

	/* Convert to base 64 */
    	base64[0] = base64_encode((bits[0] << 5) | (bits[1] << 4) | (bits[2] << 3) | (bits[3] << 2) | (bits[4] << 1) | bits[5]);
    	base64[1] = base64_encode((bits[6] << 5) | (bits[7] << 4) | (bits[8] << 3) | (bits[9] << 2) | (bits[10] << 1) | bits[11]);
	fprintf(ob_file, "%c%c\n", base64[0], base64[1]);
}

char base64_encode(unsigned char six_bits) 
{
	char base64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    	return base64_table[six_bits];
}




