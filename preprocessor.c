
#include "table.h"
#include "preprocessor.h"


static const char *OPCODES[OPCODE_COUNT] = {
"mov", "cmp", "add", "sub", "lea", 
"clr", "not", "inc", "dec", "jmp", "bne", "jsr", "red", "prn",
"rts", "stop"
};

static const char *DIRECTIVES[DIRECTIVE_COUNT] = {
".data", ".string", ".mat", ".entry", ".extern"
};

/* a function that gets the name of the file and do all the preprocessor work */
int preprocess_file(char *as_file, char *am_file, mcro_table *t){
	FILE *fp1 = fopen(as_file, "r");
	FILE *fp2 = fopen(am_file, "w");
	
	
	macro *curr = NULL; /* current macro */
	char line[MAX_LINE];
	const char *p;
	char word[MAX_WORD];
	int mcro_flag;
	int i, j, n, expanded;

	if(!fp1 || !fp2){
		fprintf(stderr, "Error: file open\n");
		return 1;
	}
	
	mcro_flag = 0;
	
	while(fgets(line, sizeof(line), fp1)){

		char *tmp = line;
		p = line;
		word[0] = '\0'; 
		expanded = 0;
		
		/* check if line length is legal */
		if(strlen(line) > COMMAND_LEN){
			fprintf(stderr, "Error: more than %d characters in command line", COMMAND_LEN);
			return 1;
		}

		while(*p && isspace((unsigned char)*tmp)) tmp++;
		if(*tmp == '\0') continue; /* skip empty line */
		if(*tmp == ';') continue; /* skip comment */
		
		/* inside a macro */
		if(mcro_flag){
			if(sscanf(line, "%31s%n", word, &n) == 1 && strcmp(word, "mcroend") == 0){
				mcro_flag = 0;
				/* reset curr macro */
				curr = NULL;

				p += n; /* pointer after word*/
				if(sscanf(p, "%31s%n", word, &n) == 1){
					fprintf(stderr, "Error: Extraneous text after end of macro\n");
					return 1;
				}
				continue; /* next line */
			}
			if(add_line_mcro_body(curr, line)){
				return 1; /* Error */
			}
			continue; /* next line */
		}		
		
		/* check if new macro starts */
		if(sscanf(line, "%31s%n", word, &n) == 1 && strcmp(word, "mcro") == 0){
		
			p += n;
			curr = malloc(sizeof *curr);
			if(!curr){
				fprintf(stderr, "Error: Malloc failed\n");
				return 1; /* malloc failed */
			}
			init_mcro(curr); /* initialize a macro */
			
			if(sscanf(p, "%31s%n", word, &n) == 1){
				p += n;
				/* check if the macro name already exists */
					for(i = 0; i<t->cnt; i++){
						if(strcmp(word, t->mcro[i]->macro_name) == 0){
							fprintf(stderr, "Error: macro name already exist\n");
							return 1;	
						}
					}
				/* if macro name is equal to asm opcode name */
				for(i = 0; i<OPCODE_COUNT; i++){
					if(strcmp(word, OPCODES[i]) == 0){
						fprintf(stderr, "Error: Illegal macro name\n");
						return 1;
					}
				}
				/* if macro name is equal to directive name */
				for(i = 0; i<DIRECTIVE_COUNT; i++){
					if(strcmp(word, DIRECTIVES[i]) == 0){
						fprintf(stderr, "Error: Illegal macro name\n");
						return 1;
					}
				}
				
				create_macro_from_line(curr, word); /* macro name */
				
				add_macro(t, curr); 
				mcro_flag = 1;
				
				
				if(sscanf(p, "%s", word) == 1){
					fprintf(stderr, "Error: Extraneous text after end of macro\n");
					return 1;
				}
			}
			continue;
		}
		/* check if the line is an existing name of macro*/
		for(i = 0; i<t->cnt; i++){
			if(strcmp(word, t->mcro[i]->macro_name) == 0){
				/* here we suppose to puts to macro body*/
				for(j = 0; j<t->mcro[i]->line_cnt; j++){
					fputs(t->mcro[i]->macro_body[j], fp2);
				}
				expanded = 1;
				break;
			}
		}
		if(expanded)
			continue;

		fputs(line, fp2); /* regular line transfer to the second file */
	}
	
	/* free all macros */
	/*for(i = 0; i<t->cnt; i++){
		macro *m = t->mcro[i];
		for(j = 0; j<m->line_cnt; j++){
			free(m->macro_body[j]);
		}
		free(m->macro_body);
		free(m->macro_name);
		free(m);
	}*/
	fclose(fp1);
	fclose(fp2);
	return 0; 
}





