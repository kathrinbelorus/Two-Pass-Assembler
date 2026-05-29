/* the first pass walks through the assembly code 
after macro expand and reads all lines and transform the instructions 
and data to numbers, then to make it a machine code */
#include "table.h"
#include "first_pass.h"

const instr INST_TABLE[] = {
	{"mov", 0},
	{"cmp", 1},
	{"add", 2},
	{"sub", 3},
	{"lea", 4},
	{"clr", 5},
	{"not", 6},
	{"inc", 7},
	{"dec", 8},
	{"jmp", 9},
	{"bne", 10},
	{"jsr", 11},
	{"red", 12},
	{"prn", 13},
	{"rts", 14},
	{"stop", 15}	
};

const char *DIR_TABLE[] = {
	".data", ".string", ".mat", ".extern", ".entry" 
};

/* the first pass walks through the file and not making a new file
	fills the symbol table 
	entry table and external labels */

int first_pass(char *am_file, SymbolTable *s_table, image *code_img, image *data_img, entries_tbl *ent_t, PendingTable *p_table, mcro_table *m_table){
	int IC = 0, DC = 0;
	int lineNum = 0;

	int symbol_flag = 0;
	int reg_flag = 0;
	int err = 0;
	int i, j, n, dir, inst, tmp, r, c, err_flag, num_cnt = 0, len; /* err_flag: read data, dir: directive, inst: instruction */
	int immediate, label, direct_reg;

	char line[MAX_LINE + 5];
	char *p; /* pointer to line */
	char *end, *src_op_name, *trg_op_name, *tmp_p;
	operand src_op, trg_op; /* operands */
	symbol s; /* a tmp symbol */
	symbol *ps = &s; /* a pointer to a tmp symbol */
	PendingLabel pl;
	char word[MAX_WORD];

	FILE *fp = fopen(am_file, "r");
	if(!fp){
		fprintf(stderr, "Error: fopen failed first pass\n");
		return 1;
	}

	
	while(fgets(line, MAX_LINE + 2, fp)){
		lineNum++;
		/* reset all variables */
		symbol_flag = 0;
		immediate = label = direct_reg = 0;
		end = NULL;
		src_op_name = NULL;
		trg_op_name = NULL;
		word[0] = '\0';
		
		/* reset opeerands */
		src_op.type = NOT_VALID;
		trg_op.type = NOT_VALID;

		p = line;

		while(isspace((unsigned char)*p)) p++; /* skip ws */
	 	if(detect_symbol(p)){
		/*-------- it is a label ----------*/
			symbol_flag = 1;
			end = strchr(p, ':');
			if(p == end) symbol_flag = 0; /* it is not a symbol */ 
			len = end - p;
			
			if(len == 0 || len>=MAX_LABEL){
				fprintf(stderr, "Error: Illegal label name length at line %d\n", lineNum);
				err++;
				continue;	
			}
			memcpy(s.symbol_name, p, len);
			s.symbol_name[len] = '\0';
			for(i = 0; i<s_table->cnt; i++){
				if(strcmp(s.symbol_name, s_table->symbols[i].symbol_name) == 0){
					fprintf(stderr, "Error: Existing label name at line %d\n", lineNum);
					err++;
					continue;
				}
			}
			if(!check_symbol_name(ps->symbol_name, m_table)){
				fprintf(stderr, "Error: Illegal symbol name at line %d\n", lineNum);
				err++;
				continue;
			}
			add_label(s_table ,ps);
			p = end + 1; /* consume ':' */
		}
		
				
		/*---- check if the next word is data directive ----*/
		if(sscanf(p, "%31s%n", word, &n) == 1){
			p += n;
			dir = is_data(word); /* data directive */
			inst = is_inst(word); /* instruction */
			/* it is a data directive: data, mat, string*/
			if(dir >= 0){
				if(symbol_flag){
					s_table->symbols[s_table->cnt-1].type = 0; /* update the symbol type to data */
					s_table->symbols[s_table->cnt-1].address = DC; /* update the symbol address to DC value */	
				}

				switch(dir){
				/* ------------------------------------------------------------------*/
					case 0: /* data array of int */
						err_flag = 0;
						num_cnt = 0;
						while(*p){ /* read at least one number */
							tmp = strtol(p, &end, 10);
							if(p == end){
								fprintf(stderr, "Error: No numbers entered in data directive at line %d\n", lineNum);
								err++;
								continue;				
							}
							p = end;
							if((unsigned char)*p != ',' && !isspace((unsigned char)*p)){
								err_flag = 1;
							}
							if(!err_flag){
								if(!add_word(data_img, code_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
								DC++;
								num_cnt++;
							}
							p++;
							while(isspace((unsigned char)*p)) p++;
							if((unsigned char)*p == ',') p++;
						}
						break;
				/* ------------------------------------------------------------------*/
					case 1: /* string array of letters */
						while(isspace((unsigned char)*p)) p++;
						if((unsigned char)*p != '"'){
							fprintf(stderr, "Error: Invalid statement at line %d\n", lineNum);
							err++;
							continue;
						}
						p++;
						/* inside string */
						while(*p && (unsigned char)*p != '"'){
							tmp = *p; /* tmp is ascii code */
							if(!add_word(data_img, code_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
							DC++; /* add one word */
							p++;
						}
						if(!*p || *p != '"'){
							fprintf(stderr, "Error: Missing closing quote in .string at line %d\n", lineNum);
							err++;
							continue;
						}
						p++; /* consume '"'*/
	
						while(isspace((unsigned char)*p)) p++;
						if((unsigned char)*p){
							fprintf(stderr, "Error: Extraneous text after string directive at line %d\n", lineNum);
							err++;
							continue;
						}
						break;
				/* ------------------------------------------------------------------*/
					case 2: /* matrix */
						/* read matric rows and coloumns */
						num_cnt = 0;
						while(isspace((unsigned char)*p)) p++;
						if((unsigned char)*p != '['){
							fprintf(stderr, "Error: Invalid statement at line %d\n", lineNum);
							err++;
							continue;
						}
						p++; /* consume '[' */
						r = strtol(p, &end, 10);
						if(p == end){
							fprintf(stderr, "Error: Invalid number at line %d\n", lineNum);
							err++;
							continue;
						}
						p = end;
						while(isspace((unsigned char)*p)) p++;
						if((unsigned char)*p != ']'){
							fprintf(stderr, "Error: Invalid statement at line %d\n", lineNum);
							err++;
							continue;
						}
						p++; /* consume ']'*/
						if((unsigned char)*p != '['){
							fprintf(stderr, "Error: Invalid statement at line %d\n", lineNum);
							err++;
							continue;
						}
						p++;
						c = strtol(p, &end, 10);
						if(p == end){
							fprintf(stderr, "Error: Invalid number at line %d\n", lineNum);
							err++;
							continue;
						}
						p = end;
						while(isspace((unsigned char)*p)) p++;
						if((unsigned char)*p != ']'){
							fprintf(stderr, "Error: Invalid statement at line %d\n", lineNum);
							err++;
							continue;
						}
						p++;
						/* read matrix numbers */
						for(i = 0; i<r*c; i++){
							err_flag = 0;
							tmp = strtol(p, &end, 10);
							if(p == end){
								while(*p && isspace((unsigned char)*p)) p++;
								if(*p != '\0'){
									err_flag = 1;
								}
							}
							if(!add_word(data_img, code_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
							DC++;
							num_cnt++;
							p = end;
							while(*p && isspace((unsigned char)*p)) p++;
							if(*p == ','){
								p++; /* consume comma */
								continue; /* next iteration */
							}		
						}
						if(err_flag){
							fprintf(stderr, "Error: Invalid mat statement at line %d\n", lineNum);
							err++;
							continue;
						}
						for(j = num_cnt; j<r*c; j++){
							if(!add_word(data_img, code_img, 0)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
							DC++;
						}
						break;
				}
			/* -------------------------------------------------------------------------------*/	 						
			}
					
					
			else if(inst >= 0){
				tmp = 0;
				tmp += inst;
				if(symbol_flag){
					s_table->symbols[s_table->cnt-1].type = 2; /* update the symbol type */
					s_table->symbols[s_table->cnt-1].address = IC; /* update the symbol address to IC */
				}
						
				switch(inst){
					case 0:			
					case 2:
					case 3:
						src_op_name = read_src_op(&p);
						if(!src_op_name || !src_op_name[0]){
							fprintf(stderr, "Error: Missing source operand at line %d\n", lineNum);
							free(src_op_name);
							err++;
							continue;
						}
								
						while(*p && isspace((unsigned char)*p)) p++; /* skips ws */

						if(*p != ','){
							fprintf(stderr, "Error: Missing comma at line %d\n", lineNum);
							free(src_op_name);
							err++;
							continue;
						}
						p++; /* consume comma */

						while(isspace((unsigned char)*p)) p++; /* skip ws */
						if(*p == ','){
							fprintf(stderr, "Error: multiple consecutive commas at line %d\n", lineNum);
							free(src_op_name);
							err++;
							continue;
							
						}
								
						trg_op_name = read_trg_op(p);
						if(!trg_op_name || !trg_op_name[0]){
							fprintf(stderr, "Error: Missing target operand at line %d\n", lineNum);
							free(trg_op_name);
							err++;
							continue;
						}
						/* source operand*/
								
						tmp_p = src_op_name;

						immediate = read_int(src_op_name, &src_op);
						label = read_label(tmp_p, &src_op);
						direct_reg = read_reg(src_op_name, &src_op);
						free(src_op_name); /* free source operand name */
						
						if(immediate){
							tmp <<= 2;
							tmp += IMMEDIATE;
						}
		
						else if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}

						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}
						else if(direct_reg){
							tmp <<= 2;
							tmp += REG_DIRECT;
						}
						else{
							fprintf(stderr, "Error: Illegal source operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* target operand */
								
						tmp_p = trg_op_name;

						label = read_label(tmp_p, &trg_op);
						direct_reg = read_reg(trg_op_name, &trg_op);
						free(trg_op_name);
	
						if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}
						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}		
						else if(direct_reg){
							tmp <<= 2;
							tmp += REG_DIRECT;
						}

						else{
							fprintf(stderr, "Error: Illegal target operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* add ARE bits */
						/* when it is instruction we need only to multiply by 4 and add zero 
						because it is ABSOLUTE (instruction) */
						tmp <<= 2;
						if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
						IC++;
						break;

					/* -------------------------------------------------------------------------------*/
	
					case 1:
						src_op_name = read_src_op(&p);
						if(!src_op_name || !src_op_name[0]){
							fprintf(stderr, "Error: Missing source operand at line %d\n", lineNum);
							free(src_op_name);
							err++;
							continue;
						}
								
						while(*p && isspace((unsigned char)*p)) p++; /* skips ws */
						
						if(*p != ','){
							fprintf(stderr, "Error: Missing comma at line %d\n", lineNum);
							free(src_op_name);
							err++;
							continue;
						}
						p++; /* consume comma */
						while(*p && isspace((unsigned char)*p)) p++;
						if(*p == ','){
							fprintf(stderr, "Error: multiple consecutive commas at line %d\n", lineNum);
							
						}
								
						trg_op_name = read_trg_op(p);
						if(!trg_op_name || !trg_op_name[0]){
							fprintf(stderr, "Error: Missing target operand at line %d\n", lineNum);
							free(trg_op_name);
							err++;
							continue;
						}

						/* source operand*/
								
						tmp_p = src_op_name;

						immediate = read_int(src_op_name, &src_op);
						label = read_label(tmp_p, &src_op);
						direct_reg = read_reg(src_op_name, &src_op);
						free(src_op_name);	
						if(immediate){
							tmp <<= 2;
							tmp += IMMEDIATE;
						}		
						else if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}
						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}		
						else if(direct_reg){
							tmp <<= 2;
							tmp += REG_DIRECT;
						}
						else{
							fprintf(stderr, "Error: Illegal source operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* target operand */
								
						tmp_p = trg_op_name;

						immediate = read_int(trg_op_name, &trg_op);
						label = read_label(tmp_p, &trg_op);
						direct_reg = read_reg(trg_op_name, &trg_op);
						free(trg_op_name);

						if(immediate){
							tmp <<= 2;
							tmp += IMMEDIATE;
						}
						else if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}
						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}
								
						else if(direct_reg){
							tmp <<= 2;
							tmp += REG_DIRECT;
						}

						else{
							fprintf(stderr, "Error: Illegal target operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* add ARE bits */
						/* when it is instruction we need only to multiply by 4 and add zero 
						because it is ABSOLUTE (instruction) */
						tmp <<= 2;
						if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
						IC++;
						break;

					/* -------------------------------------------------------------------------------*/

					case 4:
						src_op_name = read_src_op(&p);
						if(!src_op_name || !src_op_name[0]){
							fprintf(stderr, "Error: Missing source operand at line %d\n", lineNum);
							free(src_op_name);
							err++;
							continue;
						}
								
						while(isspace((unsigned char)*p)) p++;
						if(*p != ','){
							fprintf(stderr, "Error: Missing comma at line %d\n", lineNum);
							free(src_op_name);
							err++;
							continue;
						}
						p++; /* consume comma */
						while(*p && isspace((unsigned char)*p)) p++;
						if(*p == ','){
							fprintf(stderr, "Error: multiple consecutive commas at line %d\n", lineNum);
							
						}
								
						trg_op_name = read_trg_op(p);
						if(!trg_op_name || !trg_op_name[0]){
							fprintf(stderr, "Error: Missing target operand at line %d\n", lineNum);
							free(trg_op_name);
							err++;
							continue;
						}

						/* source operand*/
								
						tmp_p = src_op_name;

						label = read_label(tmp_p, &src_op);
						free(src_op_name);
								
						if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}
						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}		
						else{
							fprintf(stderr, "Error: Illegal source operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* target operand */
								
						tmp_p = trg_op_name;

						label = read_label(tmp_p, &trg_op);
						direct_reg = read_reg(trg_op_name, &trg_op);
						free(trg_op_name);	

						if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}
						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}		
						else if(direct_reg){
							tmp <<= 2;
							tmp += REG_DIRECT;
						}

						else{
							fprintf(stderr, "Error: Illegal source operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* add ARE bits */
						/* when it is instruction we need only to multiply by 4 and add zero 
						because it is ABSOLUTE (instruction) */
						tmp <<= 2;
						if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
						IC++;
						break;

							/* -------------------------------------------------------------------------------*/

					case 5:
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
					case 12:		
						trg_op_name = read_trg_op(p);
						if(!trg_op_name || !trg_op_name[0]){
							fprintf(stderr, "Error: Missing target operand at line %d\n", lineNum);
							free(trg_op_name);
							err++;
							continue;
						} 

						/* target operand */
								      
						tmp_p = trg_op_name;

						label = read_label(tmp_p, &trg_op);
						direct_reg = read_reg(trg_op_name, &trg_op);
						free(trg_op_name);

						if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}
						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}		
						else if(direct_reg){
							tmp <<= 2;
							tmp += REG_DIRECT;
						}

						else{
							fprintf(stderr, "Error: Illegal target operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* add ARE bits */
						/* when it is instruction we need only to multiply by 4 and add zero 
						because it is ABSOLUTE (instruction) */
						tmp <<= 2;
						if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
						IC++;
						break;
					case 13:
						
						trg_op_name = read_trg_op(p);
						if(!trg_op_name || !trg_op_name[0]){
							fprintf(stderr, "Error: Missing target operand at line %d\n", lineNum);
							free(trg_op_name);
							err++;
							continue;
						}	
						/* target operand */
								
						tmp_p = trg_op_name;

						immediate = read_int(trg_op_name, &trg_op);
						label = read_label(tmp_p, &trg_op);
						direct_reg = read_reg(trg_op_name, &trg_op);
						free(trg_op_name);
		
						if(immediate){
							tmp <<= 2;
							tmp += IMMEDIATE;
						}

						else if(label == 1){
							tmp <<= 2;
							tmp += DIRECT;
						}
						else if(label == 2){ /* matrix */
							tmp <<= 2;
							tmp += MATRIX_ACC;
						}		
						else if(direct_reg){
							tmp <<= 2;
							tmp += REG_DIRECT;
						}

						else{
							fprintf(stderr, "Error: Illegal target operand at line %d\n", lineNum);
							err++;
							continue;
						}
						/* add ARE bits */
						/* when it is instruction we need only to multiply by 4 and add zero 
						because it is ABSOLUTE (instruction) */
						tmp <<= 2;
						if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
						IC++;
						break;
					case 14:
					case 15:
						while(isspace((unsigned char)*p)) p++;
						if(*p && !isspace((unsigned char)*p)){
							fprintf(stderr, "Error: Extraneous text after statement at line %d\n", lineNum);
							err++;
							continue;
						}
						tmp <<= 6;
						if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
						IC++;
						break;	
				}	
				/* handle source operand */

				tmp = 0;
				reg_flag = 0;
				if(src_op.type == OP_IMMEDIATE){
					tmp += src_op.imm;
					tmp <<= 2;
					if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					IC++;
				}	
				if(src_op.type == OP_LABEL){
					if(!add_word(code_img, data_img, 0)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					strcpy(pl.label_name, src_op.label);
					pl.address_code = IC;
					IC++;
					if(!add_to_p(p_table, &pl)){
						fprintf(stderr, "Error: pending table\n");
						err++;
						continue;
					}
				}
				if(src_op.type == OP_MATRIX){
					if(!add_word(code_img, data_img, 0)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					strcpy(pl.label_name, src_op.label);
					pl.address_code = IC;
					IC++;
					if(!add_to_p(p_table, &pl)){
						fprintf(stderr, "Error: pending table\n");
						err++;
						continue;
					}
					tmp += src_op.row;
					tmp <<= 4;
					tmp += src_op.col;
					tmp <<= 2;
					if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					IC++;
				}
				if(src_op.type == OP_REGISTER){
					reg_flag = 1;
					tmp += src_op.reg;
					tmp <<= 4;
					if(trg_op.type == OP_REGISTER)
						tmp += trg_op.reg;
					tmp <<= 2;
					if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					IC++;
				}

				/* handle target operand */
				tmp = 0;
				if(trg_op.type == OP_IMMEDIATE){
					tmp += trg_op.imm;
					tmp <<= 2;
					if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					IC++;
				}
				if(trg_op.type == OP_LABEL){
					if(!add_word(code_img, data_img, 0)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					strcpy(pl.label_name, trg_op.label);
					pl.address_code = IC;
					IC++;
					if(!add_to_p(p_table, &pl)){
						fprintf(stderr, "Error: pending table\n");
						err++;
						continue;
					}
				}
				if(trg_op.type == OP_MATRIX){
					if(!add_word(code_img, data_img, 0)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					strcpy(pl.label_name, trg_op.label);
					pl.address_code = IC;
					IC++;
					if(!add_to_p(p_table, &pl)){
						fprintf(stderr, "Error: pending table\n");
						err++;
						continue;
					}
					tmp += trg_op.row;
					tmp <<= 4;
					tmp += trg_op.col;
					tmp <<= 2;
					if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					IC++;
				}
				if(trg_op.type == OP_REGISTER && !reg_flag){
					tmp += trg_op.reg;
					tmp <<= 2;
					if(!add_word(code_img, data_img, tmp)){ /* add number to data img */
									fprintf(stderr, "Error: There are too many lines in the file\n");
									err++;
									continue;
								}
					IC++;
				}
			}
			/* entry handle */
			else if(strcmp(word, ".entry") == 0){
				if(symbol_flag == 1)
					printf("Warning: Label name before entry directive\n");
				if(read_entry_label(p, ent_t, m_table)) continue;
				else{
					fprintf(stderr, "Error: Illegal label name at line %d\n", lineNum);
					err++;
					continue;
				}
			}
			/* extern handle */
			else if(strcmp(word, ".extern") == 0){
				if(symbol_flag == 1)
					printf("Warning: Label name brfore extern directive\n");
				if(read_extern_label(p, s_table, m_table)) continue;
				else{
					fprintf(stderr, "Error: Illegal label name at line %d\n", lineNum);
					err++;
					continue;
				}
			}

			else{
				fprintf(stderr, "Error: invalid statement at line %d\n", lineNum);
				err++;
				continue;
			}
		}		
	}

	for(i = 0; i<p_table->cnt; i++){
		int found = 0;
		for(j = 0; j<s_table->cnt; j++){
			if(strcmp(p_table->labels[i].label_name, s_table->symbols[j].symbol_name) == 0){
				found = 1;
				break;
			}
		}
		if(!found){
			err++;
			fprintf(stderr, "Error: No such label in file\n");
			continue;
		}
	}
	
	/* update the addresses of labels in SymbolTable 
	external labels is still address 0*/
		
	for(i = 0; i<s_table->cnt; i++){
		if(s_table->symbols[i].type == data)
			s_table->symbols[i].address = s_table->symbols[i].address + IC + STARTING;
		if(s_table->symbols[i].type == code)
			s_table->symbols[i].address += STARTING;
	}

	/* update address of entries */

	for(i = 0; i<ent_t->entry_cnt; i++){
		for(j = 0; j<s_table->cnt; j++){
			if(strcmp(ent_t->entries[i].entry_label, s_table->symbols[j].symbol_name) == 0){
				ent_t->entries[i].address = s_table->symbols[j].address;
				if(s_table->symbols[j].type == external){
					fprintf(stderr, "Error: label is both external and entry\n");
					err++;
					continue;
				}
				break;
			}
		}
	}
	
	if(err > 0) return 1; /* first pass failed */
	return 0; /* first pass success */
}























