
#include "table.h"
#include "preprocessor.h"

/* a function that gets macro address 
n is the name of the macro i want to add*/
int create_macro_from_line(macro *p, char *n){
	p->macro_name = (char *)malloc(strlen(n)+1);
	if(p->macro_name == NULL){
		fprintf(stderr, "Error: malloc\n");
		return 1;
	}
	strcpy(p->macro_name, n);
	return 0;
}

/* a function that adds a line to the macro body */	
/*int add_line_mcro_body(macro *m, char *line){
	char **tmp_body;
	char *copy;
	
	tmp_body = realloc(m->macro_body, (m->line_cnt + 1) * sizeof(char *));
	if(tmp_body == NULL){
		fprintf(stderr, "Error: realloc add_line_mcro_body\n");
		return 1;
	}
	m->macro_body = tmp_body;
	
	copy = malloc(strlen(line) + 1);
	if(copy == NULL){
		fprintf(stderr, "Error: malloc add_line_mcro_body\n");
		return 1;
	}
	strcpy(copy, line);
	m->macro_body[m->line_cnt] = copy;
	m->line_cnt++;
	return 0;
}*/


int add_line_mcro_body(macro *m, char *line){
	m->macro_body[m->line_cnt] = malloc(MAX_LINE * sizeof(char));
	if(!(m->macro_body[m->line_cnt])){
		return 1;/* error */
	}
	
	strcpy(m->macro_body[m->line_cnt], line);
	m->line_cnt++;
	return 0; /*success */
}

void free_macro(macro *m){
	int i;
	for(i = 0; i<m->line_cnt; i++){
		free(m->macro_body[i]);
		m->macro_body[i] = NULL;
	}
	free(m->macro_name);
	m->macro_name = NULL;
	m->line_cnt = 0;
}








