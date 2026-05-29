
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define ABSOLUTE 0
#define RELOCATABLE 2
#define EXTERNAL 1
#define ADDRESS_WIDTH 4
#define STARTING 100
#define WORD_BITS 10
#define LINE_WIDTH (WORD_BITS/2)

extern const instr INST_TABLE[];
extern const char *DIR_TABLE[];

/* Helper functions */
char *convert_to_base_padded(int num, int width);
char *convert_to_abcd(const char *s);
char *convert_num(int num);
int second_pass(SymbolTable *st, PendingTable *pt, image *code_img, image *data_img, char *ob_file, char *ent_file, char *ext_file, entries_tbl *ent_t);

