
#include "table.h"
#include "first_pass.h"


/* checks if the first word is a directive */
int is_data(char *p){
	int i;
	for(i = 0; i<3; i++){
		if(strcmp(p, DIR_TABLE[i]) == 0){
			return i;
		}
	}
	return -1;
}

/* checks if the first word is an instruction */
int is_inst(char *str){
	int i;
	for(i = 0; i<OPCODE_COUNT; i++){
		if(strcmp(str, INST_TABLE[i].name) == 0)
			return i;
	}
	return -1;
}

/* a function that detects if there is a label at the start of the line */
int detect_symbol(char *p){
	if(!p) return 0;
	while(*p && isspace((unsigned char)*p)) p++;
	if(!isalpha((unsigned char)*p)) return 0; /* first char has to be a letter */
	while(*p && (isalpha((unsigned char)*p) || isdigit((unsigned char)*p))) p++;
	if((unsigned char)*p != ':') return 0; /* it is not a label */
	return 1; /* it is a label */
}


/* a function that checks if the label is a legal label name */
int check_symbol_name(char *p, mcro_table *t){
	int i, len;
	char *tmp = p;
	if(!p) return 0;
	len = strlen(p);
	if(len >= MAX_LABEL) return 0;
	if(!isalpha((unsigned char)*tmp)) return 0; /* first char is a letter */
	tmp++;
	for(i = 1; i<len; i++){ /* only letters and digits allowed */
		if(!isalpha((unsigned char)*tmp) && !isdigit((unsigned char)*tmp)) 
			return 0;
		tmp++;
	}
	for(i = 0; i<DIRECTIVE_COUNT; i++){ /* not a directive name */
		if(strcmp(p, DIR_TABLE[i]) == 0)
			return 0;
	}
	for(i = 0; i<OPCODE_COUNT; i++){ /* not an instruction name */
		if(strcmp(p, INST_TABLE[i].name) == 0)
			return 0;
	}
	for(i = 0; i<t->cnt; i++){ /* not a macro name */
		if(strcmp(p, t->mcro[i]->macro_name) == 0)
			return 0;
	}
	return 1;
}


/* a function that reads the source operand 
reads only in function that has a source operand */
char *read_src_op(char **c){
	int len;
	char *out, *end, *p;
	if(c == NULL || *c == NULL) return NULL;
	p = *c;
	while(*p && isspace((unsigned char)*p)) p++; /* skip ws */
	if(!*p) return NULL;
	end = strchr(p, ',');
	if(p == end)
		return NULL;
	if(end)
		len = end - p;
	else{
		len = strlen(p);
		end = p + strlen(p);
	} 
	out = (char *)malloc(len+1);
	if(!out)
		return NULL;
	memcpy(out, p, len);
	out[len] = '\0';
	*c = end; /* update pointer to the caller */
	return out;
}

/* a function that reads the target operand */
char *read_trg_op(char *p){
	
	int len;
	char *out;
	
	if(p == NULL) return NULL;
	while(*p && isspace((unsigned char)*p)) p++;
	len = strlen(p);
	out = (char *)malloc(len+1);
	if(!out) return NULL; 
	memcpy(out, p, len+1);
	return out;
}



int read_int(char *p, operand *op){
	/* op pointer to the src operand
	p pointer to the src operand we read */ 
	char *end;
	int v;
	if(p == NULL || op == NULL)
		return 0;
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != '#')
		return 0; /* not an integer */
	p++;
	v = strtol(p, &end, 10);
	if(end == p)
		return 0;
	p = end;
	if(v<LOWER_LIMIT || v>UPPER_LIMIT)
		return 0; /* number range is between 0-255 */
	if(*p && !isspace((unsigned char)*p))
		return 0; /* after the number can not be any other char*/
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p && !isspace((unsigned char)*p)) return 0;
	op->imm = v;
	op->type = OP_IMMEDIATE;
	return 1; /* success it is a legal number */
}

int read_reg(char *p, operand *op){
	int r;
	char *end;
	if(p == NULL)
		return 0;
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != 'r')
		return 0;
	p++; /* consume 'r' */
	r = strtol(p, &end, 10);
	if(p == end) return 0;
	else if(r<1 || r>7) return 0;
	p = end;
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != '\0') return 0;
	op->reg = r;
	op->type = OP_REGISTER; 
	return 1;
}

int read_label(char *p, operand *op){
	int n = 0;
	if(p == NULL || op == NULL)
		return 0;
	while(*p && isspace((unsigned char)*p)) p++;
	if(!isalpha((unsigned char)*p)) return 0;
	while(*p && (isalpha((unsigned char)*p) || isdigit((unsigned char)*p))){
		if(n>=MAX_LABEL-1)
			return 0;
		op->label[n++] = *p++;
	}
	op->label[n] = '\0';
	if(*p == '['){
		/* it can be matrix */
		if(parse_matrix(p, op)) return 2; /* 2 means is a matrix */
	}
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p) return 0;
	if(strcmp(op->label, "r1") == 0 || strcmp(op->label, "r2") == 0 || strcmp(op->label, "r3") == 0 || strcmp(op->label, "r4") == 0 || strcmp(op->label, "r5") == 0 || strcmp(op->label, "r6") == 0 || strcmp(op->label, "r7") == 0) return 0;
	op->type = OP_LABEL; /* if there will be matrix we will change it */
	return 1;
}

int read_entry_label(char *p, entries_tbl *t, mcro_table *m){
	int i;
	entry_key entry;
	char word[MAX_WORD];
	if(!p || !t) return 0;
	if(sscanf(p, "%32s", word) == 1){
		if(!check_symbol_name(word, m)) return 0;
		for(i = 0; i<t->entry_cnt; i++){
			if(strcmp(word, t->entries[i].entry_label) == 0)
				return 0;
		}
		/* add to entries table */
		strcpy(entry.entry_label, word);
		entry.address = 0;
		if(!add_entry(t, &entry)) return 0;
		return 1; /* success */
	}
	else return 0; 
}

int read_extern_label(char *p, SymbolTable *t, mcro_table *m){
	int i;
	symbol s;
	symbol *sp = &s;
	char word[MAX_WORD];
	if(!p || !t) return 0;
	if(sscanf(p, "%32s", word) == 1){
		if(!check_symbol_name(word, m)) return 0; /* illegal label name */
		for(i = 0; i<t->cnt; i++){
			if(strcmp(word, t->symbols[i].symbol_name) == 0) return 0;
		}
		/* add to table */
		strcpy(sp->symbol_name, word);
		sp->address = 0;
		sp->type = external;
		if(!add_label(t, sp)) return 0;
		return 1; /* success */
	}
	else return 0;
}

int parse_matrix(char *p, operand *op){
	int r, c;
	if(p == NULL || op == NULL) return 0;
	
	if(*p != '[') return 0; /* no matrix */
	p++; /* consume '['*/
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != 'r') return 0;
	p++; /* consume 'r' */
	if(*p < '0' || *p > '7') return 0; /* out of register range */
	r = *p - '0'; /* number of row register */
	p++; /* consume row number */
	
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != ']') return 0;
	p++; /* consume ']' */
	if(*p != '[') return 0;
	p++; /* consume '['*/
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != 'r') return 0;
	p++; /* consume 'r' */
	if(*p < '0' || *p > '7') return 0; /* out of register range */
	c = *p -'0'; /* number of coloumn register */
	p++; /* consume coloumn number */
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != ']') return 0;
	p++;
	while(*p && isspace((unsigned char)*p)) p++;
	if(*p != '\0') return 0; /* if after '[' not null - failed */
	
	op->row = r;
	op->col = c;
	op->type = OP_MATRIX;
	return 1; /* success */
}

