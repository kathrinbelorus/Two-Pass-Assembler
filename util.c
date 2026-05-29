
#include "util.h"

/* a function that gets a pointer to a file name, adds .as to it
and don't change the original name*/

char *add_as(char *fileName){
	unsigned len = strlen(fileName);
	char *suffix = ".as";
	unsigned suff_len = strlen(suffix);
	char *newFileName = malloc(len+suff_len+1);
	if(!newFileName) { 
		fprintf(stderr, "malloc\n");
		exit(1);
	}
	strcpy(newFileName, fileName);
	strcat(newFileName, suffix);
	return newFileName;
}

char *add_am(char *fileName){
	unsigned len = strlen(fileName);
	char *suffix = ".am";
	unsigned suff_len = strlen(suffix);
	char *newFileName = malloc(len+suff_len+1);
	if(!newFileName) { 
		fprintf(stderr, "malloc\n");
		exit(1);
	}
	strcpy(newFileName, fileName);
	strcat(newFileName, suffix);
	return newFileName;
}

char *add_ob(char *fileName){
	unsigned len = strlen(fileName);
	char *suffix = ".ob";
	unsigned suff_len = strlen(suffix);
	char *newFileName = malloc(len+suff_len+1);
	if(!newFileName) { 
		fprintf(stderr, "malloc\n");
		exit(1);
	}
	strcpy(newFileName, fileName);
	strcat(newFileName, suffix);
	return newFileName;
}

char *add_ent(char *fileName){
	unsigned len = strlen(fileName);
	char *suffix = ".ent";
	unsigned suff_len = strlen(suffix);
	char *newFileName = malloc(len+suff_len+1);
	if(!newFileName) { 
		fprintf(stderr, "malloc\n");
		exit(1);
	}
	strcpy(newFileName, fileName);
	strcat(newFileName, suffix);
	return newFileName;
}

char *add_ext(char *fileName){
	unsigned len = strlen(fileName);
	char *suffix = ".ext";
	unsigned suff_len = strlen(suffix);
	char *newFileName = malloc(len+suff_len+1);
	if(!newFileName) { 
		fprintf(stderr, "malloc\n");
		exit(1);
	}
	strcpy(newFileName, fileName);
	strcat(newFileName, suffix);
	return newFileName;
}


