
#include "table.h"
#include "util.h"
#include "preprocessor.h"
#include "first_pass.h"
#include "second_pass.h"



int main(int argc, char *argv[]){

	int i;
	int pp, fp, sp;
	char **as_files;
	char **am_files;
	char **ob_files;
	char **ent_files;
	char **ext_files;

	if(argc < 2){
		fprintf(stderr, "No assembly files found\n");
		exit(1);
	}
	
	as_files = malloc(argc * sizeof (*as_files));
	if(!as_files){
		fprintf(stderr, "malloc as_files\n");
		exit(1);
	}

	am_files = malloc(argc * sizeof (*am_files));
	if(!am_files){
		fprintf(stderr, "malloc am_files\n");
		exit(1);
	}

	ob_files = malloc(argc * sizeof (*ob_files));
	if(!ob_files){
		fprintf(stderr, "malloc ob_files\n");
		exit(1);
	}

	ent_files = malloc(argc * sizeof (*ent_files));
	if(!ent_files){
		fprintf(stderr, "malloc ent_files\n");
		exit(1);
	}

	ext_files = malloc(argc * sizeof (*ext_files));
	if(!ext_files){
		fprintf(stderr, "malloc ext_files\n");
		exit(1);
	}


	for(i = 1; i<argc; i++){
		char *as_file = add_as(argv[i]);
		as_files[i] = as_file;
	}
	
	for(i = 1; i<argc; i++){
		char *am_file = add_am(argv[i]);
		am_files[i] = am_file;
	}

	for(i = 1; i<argc; i++){
		char *ob_file = add_ob(argv[i]);
		ob_files[i] = ob_file;
	}

	for(i = 1; i<argc; i++){
		char *ent_file = add_ent(argv[i]);
		ent_files[i] = ent_file;
	}

	for(i = 1; i<argc; i++){
		char *ext_file = add_ext(argv[i]);
		ext_files[i] = ext_file;
	}
	
	/* send all files to preprocessor
	then to first_pass
	then to second pass*/

	for(i = 1; i<argc; i++){
		mcro_table m_table; /* macro table */
		SymbolTable s_table;
		entries_tbl ent_tbl;
		image code_img, data_img;
		PendingTable p_table;

		/* initialization of neccessery tables for file */
		init_mcro_table(&m_table);
		init_sym_table(&s_table);
		init_entries_table(&ent_tbl);
		init_pending_table(&p_table);
		
		/* here we initialize code and data image */ 
		init_image(&code_img);
		init_image(&data_img);
		
		pp = preprocess_file(as_files[i], am_files[i], &m_table);
		if(!pp)
			fp = first_pass(am_files[i], &s_table, &code_img, &data_img, &ent_tbl, &p_table, &m_table);

		else goto cleanup;
		if(!fp)
			sp = second_pass(&s_table, &p_table, &code_img, &data_img, ob_files[i], ent_files[i], ext_files[i], &ent_tbl);

		else goto cleanup;
		
		if(sp) goto cleanup; 
		
		goto cleanup; /* all steps succeded, clean up the file names of this iteration */
		cleanup:
		
		/* free table */
		free_image(&code_img);
		free_image(&data_img); 
		/* free file names */
		free(as_files[i]);
		free(am_files[i]);
		free(ob_files[i]);
		free(ent_files[i]);
		free(ext_files[i]);
		/* free macro table */
		free_macro_table(&m_table);
		continue; /* next iteration */
	}
	free(as_files);
	free(am_files);
	free(ob_files);
	free(ent_files);
	free(ext_files);
	return 0;

}

