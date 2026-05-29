#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define COMMAND_LEN 80
#define MAX_LINE (COMMAND_LEN+1)
#define MAX_WORD 32
#define MAX_NUM 256
#define MAX_MACROS 156
#define OPCODE_COUNT 16
#define DIRECTIVE_COUNT 5

extern const instr INST_TABLE[];
extern const char *DIR_TABLE[];

int preprocess_file(char *as_file, char *am_file, mcro_table *t);
int create_macro_from_line(macro *p, char *n);
int add_line_mcro_body(macro *m, char *line);
void free_macro_table(mcro_table *table);
void free_macro(macro *m);


