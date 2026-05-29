#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define STARTING 100
#define COMMAND_LEN 80
#define MAX_LINE (COMMAND_LEN+1)
#define MAX_PROJECT_LINES 156
#define MAX_SYMBOLS 156
#define MAX_ENTRY 78
#define MAX_WORD 32
#define MAX_LABEL 31
#define LOWER_LIMIT (-128)
#define UPPER_LIMIT 127
#define IMMEDIATE 0
#define DIRECT 1
#define MATRIX_ACC 2
#define REG_DIRECT 3
#define ABSOLUTE 0
#define RELOCATABLE 2
#define EXTERNAL 1
#define OPCODE_COUNT 16
#define DIRECTIVE_COUNT 5

extern const instr INST_TABLE[];
extern const char *DIR_TABLE[];

typedef enum{ NOT_VALID = -1, OP_IMMEDIATE = 0, OP_LABEL = 1, OP_MATRIX = 2, OP_REGISTER = 3 }op_type;

typedef struct{
	op_type type;
	int imm;
	int reg;
	char label[MAX_LABEL];
	int row, col;
}operand;

int is_data(char *p);
int is_inst(char *str);
int detect_symbol(char *p);
int check_symbol_name(char *p, mcro_table *t);
char *read_src_op(char **c);
char *read_trg_op(char *p);
int read_int(char *p, operand *op);
int read_reg(char *p, operand *op);
int read_label(char *p, operand *op);
int read_entry_label(char *p, entries_tbl *t, mcro_table *m);
int read_extern_label(char *p, SymbolTable *t, mcro_table *m);
int parse_matrix(char *p, operand *op);
int first_pass(char *am_file, SymbolTable *s_table, image *code_img, image *data_img, entries_tbl *ent_t, PendingTable *p_table, mcro_table *m_table);



