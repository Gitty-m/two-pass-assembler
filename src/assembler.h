/* Main file, receiving source file and sending to pre-assembler and transitions*/
#ifndef _MAIN_H
#define _MAIN_H

#define LMAX 32 /* Maximum length of a label */
#define ERROR -1 /* Error flag */
#define MAX_MEMORY 1024 /* Maximum memory size */
#define concat_and_alloc(s1,s2) strcat(strcpy(malloc(strlen(s1) + strlen(s2) + 1),s1),s2)

extern int ic;
extern int dc;

enum types{
	FW, RW, MW}; /* The type of word */

typedef struct lb { /* A data structure that will contain the labels */
	char name[LMAX]; /* label name */ 
	int namber_line; /* The line number in which it appears */
	int ex_or_en; /* 1- if the label is entered, 0- if it is external */
	struct lb* next;
}labels_ex_en;

typedef struct l { /* A data structure that will contain the labels */
	char name[LMAX]; /* label name */ 
	int address; /* label address */
	int co_or_da; /* 1- if the label is associated with a code, 0- if the label is associated with the data */
	struct l* next;
}labels;

typedef struct { /* Division of the first word */
	unsigned int are:2; /* ARE */
	unsigned int taddress:3; /* Addressing a target operand */
	unsigned int opcode:4; /* opcode */
	unsigned int saddress:3; /* Addressing a sourcer operand */
}firstw;

typedef struct { /* Word for immediate and direct operands */
	char name_lab[LMAX];
	unsigned int are:2;
	unsigned int oprand:10;
}morew;

typedef struct { /* word for register operands */
	unsigned int are:2;
	unsigned int targetr:5;
	unsigned int sourcer:5;
}registerw;

typedef struct { /* word for data */
	unsigned int datab:12;
}dataw;

typedef struct { /* Command translation words into bits */
	int type; /* The type of word */
	union { 
		firstw fw; /* First word in each command line */
		morew mw; /* Another word if present (for immediate and direct operands) */
		registerw rw; /* A word for an operand register */
		dataw dw; /* data word */
	}word_type;
}word;

/* Label structure release functioLabel structure release function */
void free_labels(labels* head);

/*    Function to release the structure of the entry and extern labels */
void free_e_labels(labels_ex_en* head);
#endif

