
#include "table.h"

/* function to initialize a macro_table 
gets a pointer to a macro table */
void init_mcro_table(mcro_table *p){
	int i;
	p->cnt = 0;
	for(i = 0; i<MAX_MACROS; i++){
		p->mcro[i] = NULL;
	}
}

/* function to initialize a macro */
void init_mcro(macro *p){
	int i;
	p->macro_name = NULL;
	for(i = 0; i<MAX_MACROS; i++){
		p->macro_body[i] = NULL;
	}
	p->line_cnt = 0;
}

/* function to add macro to table */
int add_macro(mcro_table *t, macro *m){
	if(t->cnt >= MAX_MACROS){
		return 1;
	}
	t->mcro[t->cnt++] = m;
	return 0;
}

/* a function to initialize an image (code and data) */
void init_image(image *img){
	img->words = NULL;
	img->cnt = 0;
}

/* a function that initializing a pending table
cpntains the instruction that are using labels */
void init_pending_table(PendingTable *t){
	t->cnt = 0;
}

/* a  function that initializing a symbol table */
void init_sym_table(SymbolTable *t){
	t->cnt = 0;
}

/* a function that initializing a entries table */
void init_entries_table(entries_tbl *et){
	et->entry_cnt = 0;
}	

/* a function that adds a symbol to symbol table */
int add_label(SymbolTable *t, symbol *s){
	int i;
	for(i = 0; i<t->cnt; i++){
		if(strcmp(s->symbol_name, t->symbols[i].symbol_name) == 0)
			return 0;
	} 
	
	if(t->cnt >= MAX_SYMBOLS){
		return 0;
	}
	t->symbols[t->cnt++] = *s;
	return 1; /* success */ 
}

/* a function that adds a symbol to entries table
 found after .entry directive */
int add_entry(entries_tbl *et, entry_key *e){
	if(et->entry_cnt >= MAX_ENTRY) return 0;
	/* check if the entry is already in */
	et->entries[et->entry_cnt++] = *e;
	return 1;
}

/* a function that adds word to code image or data image */
int add_word(image *img_add, image *img_check, int word){
	int *tmp;
	if(img_add->cnt + img_check->cnt >= MAX_PROJECT_LINES){
		fprintf(stderr, "Error: Image overflow (cnt=%d cap=%d)\n", (img_add->cnt)+(img_check->cnt), MAX_PROJECT_LINES);
		return 0;
	}
	tmp = realloc(img_add->words, (img_add->cnt + 1) * sizeof *tmp);
	if(!tmp){
		fprintf(stderr, "Error: realloc image\n");
		return 0; /* failed */
	}
	
	img_add->words = tmp;
	img_add->words[img_add->cnt++] = word;
	return 1; /* success */
}

/* a function that adds a label to pending table */
int add_to_p(PendingTable *p, PendingLabel *pl){
	if(!p || !pl) return 0;
	if(p->cnt >= MAX_PENDING) return 0;
	p->labels[p->cnt++] = *pl;
	return 1; /* success */
}

/* a function that free the images (code and data) */
void free_image(image *img){
    if(img->words != NULL){
        free(img->words);
        img->words = NULL;
    }
    img->cnt = 0;
}

void free_macro_table(mcro_table *t){
	int i, j;
	if(!t) return;
	for(i = 0; i<t->cnt; i++){
		if(t->mcro[i]){
			if(t->mcro[i]->macro_name){
				free(t->mcro[i]->macro_name);
				t->mcro[i]->macro_name = NULL;
			}
			
			if(t->mcro[i]->macro_body){
				for(j = 0; j<t->mcro[i]->line_cnt; j++){
					if(t->mcro[i]->macro_body[j]){
						free(t->mcro[i]->macro_body[j]);
						t->mcro[i]->macro_body[j] = NULL;
					}
				}
			}
			t->mcro[i]->line_cnt = 0;
			free(t->mcro[i]);
			t->mcro[i] = NULL;
		}
	}
	t->cnt = 0;
}






