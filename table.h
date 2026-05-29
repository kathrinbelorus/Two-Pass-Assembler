#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_LABEL 31
#define COMMAND_LEN 80
#define MAX_LINE (COMMAND_LEN+1)
#define MAX_PROJECT_LINES 156
#define MAX_SYMBOLS 156
#define MAX_MACROS 156
#define MAX_PENDING 312
#define MAX_ENTRY 78
#define MAX_WORD 32
#define MAX_LABEL 31
#define IMMEDIATE 0
#define DIRECT 1
#define MATRIX_ACC 2
#define REG_DIRECT 3
#define ABSOLUTE 0
#define RELOCATABLE 2
#define EXTERNAL 1

typedef struct{
	char *name;
	int opcode;
} instr;

extern const instr INST_TABLE[];
extern const char *DIR_TABLE[];

typedef enum{ data, external, code} symbol_type;

/* macro */
typedef struct{
	char *macro_name;
	char *macro_body[MAX_MACROS];	
	int line_cnt;
}macro; 

/* macro table */
typedef struct {
	macro *mcro[MAX_MACROS]; /* pointer to macro */
	int cnt; /* counts how many macro are in the table */
} mcro_table;

/* image - code and data */
typedef struct{
	int *words;
	int cnt;
}image;

/* symbol */
typedef struct{
	char symbol_name[MAX_LABEL];
	int address;
	symbol_type type;
} symbol;

/* symbol table */
typedef struct{
	symbol symbols[MAX_SYMBOLS];
	int cnt;	
}SymbolTable;

/* entry */
typedef struct{
	char entry_label[MAX_LABEL];
	int address;
}entry_key;

/* entries table */
typedef struct{
	entry_key entries[MAX_ENTRY];
	int entry_cnt;
}entries_tbl;

/* pending label */
typedef struct{
	char label_name[MAX_LABEL];
	int address_code;
}PendingLabel;

/* pending labels table */
typedef struct{
	PendingLabel labels[MAX_PENDING];
	int cnt;
}PendingTable;

/* function declerations */
void init_mcro_table(mcro_table *p);
void init_mcro(macro *p);
int add_macro(mcro_table *t, macro *m);
void init_image(image *img);
void init_pending_table(PendingTable *t);
void init_sym_table(SymbolTable *t);
void init_entries_table(entries_tbl *et);
int add_label(SymbolTable *t, symbol *s);
int add_entry(entries_tbl *et, entry_key *e);
int add_word(image *img_add, image *img_check, int word);
int add_to_p(PendingTable *p, PendingLabel *pl);
void free_image(image *img);

