
#include "table.h"
#include "second_pass.h"


int second_pass(SymbolTable *st, PendingTable *pt, image *code_img, image *data_img, char *ob_file, char *ent_file, char *ext_file, entries_tbl *ent_t){
	
	int i, j;
	int word;
	int ext_flag = 0;
	char *tmp_addr;
	char *add_addr;
	char *num4base;
	char *num4letters;
	
	FILE *fp_ext = NULL;
	FILE *fp_ent = NULL;
	FILE *fp_ob = NULL;
	
	/* update addresses of labels helped by pending table and 
	symbol table from first pass, and make an ext file 
	of external */
	for(i = 0; i<pt->cnt; i++){
		word = 0;
		for(j = 0; j<st->cnt; j++){
			if(strcmp(pt->labels[i].label_name, st->symbols[j].symbol_name) == 0){
				word += st->symbols[j].address;
				word <<= 2;
				if(st->symbols[j].type == external){
					word += EXTERNAL;
					if(!ext_flag){
						ext_flag = 1;
						fp_ext = fopen(ext_file, "w");
						if(!fp_ext){
							fprintf(stderr, "Error: ext file not opened\n");
							return 1; /* error */
						}
					}
					/* here we need to convert number to 4 base */
					fprintf(fp_ext, "%s\t", pt->labels[i].label_name); /* print to ext file */
					tmp_addr = convert_to_base_padded(pt->labels[i].address_code + STARTING, 4);
					add_addr = convert_to_abcd(tmp_addr);
					fprintf(fp_ext, "%s\n", add_addr);
					free(tmp_addr);
					free(add_addr);
				}
				else{
					word += RELOCATABLE;
				}
				code_img->words[pt->labels[i].address_code] = word;
				break;
			}
		}
	}
	if(fp_ext){
		fclose(fp_ext);
		fp_ext = NULL;
	}

	/* make ent file */
	if(ent_t->entry_cnt>0){
		fp_ent = fopen(ent_file, "w");
		if(!fp_ent){
			fprintf(stderr, "Error: failed to open entries file\n");
			return 1;
		}
		for(i = 0; i<ent_t->entry_cnt; i++){
			fprintf(fp_ent, "%s\t", ent_t->entries[i].entry_label);
			tmp_addr = convert_to_base_padded(ent_t->entries[i].address, 4);
			add_addr = convert_to_abcd(tmp_addr);
			fprintf(fp_ent, "%s\n", add_addr);
			free(tmp_addr);
			free(add_addr);
		}
		fclose(fp_ent);
		fp_ent = NULL;
	}

	/* make ob file */
	fp_ob = fopen(ob_file, "w");
	if(!fp_ob){
		fprintf(stderr, "Error: failed to open file object\n");
		return 1;
		if(fp_ext){
			fclose(fp_ext);
			fp_ext = NULL;
		}
		if(fp_ent){
			fclose(fp_ent);
			fp_ent = NULL;
		}
	}
	num4base = convert_num(code_img->cnt);
	num4letters = convert_to_abcd(num4base);
	fprintf(fp_ob, "%s\t", num4letters);
	free(num4base);
	free(num4letters);
	num4base = convert_num(data_img->cnt+1);
	num4letters = convert_to_abcd(num4base);
	fprintf(fp_ob, "%s\n", num4letters);
	free(num4base);
	free(num4letters);

	/* code image */
	for(i = 0; i<code_img->cnt; i++){
		tmp_addr = convert_to_base_padded(STARTING+i, ADDRESS_WIDTH);
		add_addr = convert_to_abcd(tmp_addr);
		fprintf(fp_ob, "%s\t", add_addr);
		free(tmp_addr);
		free(add_addr);
		tmp_addr = convert_to_base_padded(code_img->words[i], LINE_WIDTH);
		add_addr = convert_to_abcd(tmp_addr);
		fprintf(fp_ob, "%s\n", add_addr);
		free(tmp_addr);
		free(add_addr);
	}
	
	/* data image */
	for(j = 0; j<data_img->cnt; j++){
		tmp_addr = convert_to_base_padded(STARTING+i+j, ADDRESS_WIDTH);
		add_addr = convert_to_abcd(tmp_addr);
		fprintf(fp_ob, "%s\t", add_addr);
		free(tmp_addr);
		free(add_addr);
		tmp_addr = convert_to_base_padded(data_img->words[j], LINE_WIDTH);
		add_addr = convert_to_abcd(tmp_addr);
		fprintf(fp_ob, "%s\n", add_addr);
		free(tmp_addr);
		free(add_addr);
	}
	fclose(fp_ob);
	fp_ob = NULL;

	return 0; /* success */
	
}








