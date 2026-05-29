
#include "table.h"
#include "second_pass.h"

/* converts number in 10 base to number in 4 base
with the right width, 5 for word, 4 for address
if there are not enough numbers the function padding
the number with zeros , returns a pointer to the string */
char *convert_to_base_padded(int num, int width){
	int i = 0, j;
	const int base = 4;
	char *tmp = malloc(width+1);
	if(!tmp) return NULL;
	if(num == 0){
		tmp[i++] = '0';
	}
	else{
		while(num>0){
			int digit = num % base;
			tmp[i++] = digit + '0';
			num /= base;
		}
	}
	while(i<width){
		tmp[i++] = '0';
	}
	tmp[i] = '\0';
	/* reverse the order */
	for(j = 0; j<i/2; j++){
		char c = tmp[j];
		tmp[j] = tmp[i-j-1];
		tmp[i-j-1] = c;
	}
	return tmp;
}

/* converts a number (of base 4) to letters 
the function returns a pointer to the string */
char *convert_to_abcd(const char *s){
	int len = strlen(s);
	int i;
	char *tmp = malloc(len+1);
	if(!tmp) return NULL;
	for(i = 0; i<len; i++){
		if((unsigned char)s[i] == '0')
			tmp[i] = 'a';
		else if((unsigned char)s[i] == '1')
			tmp[i] = 'b';
		else if((unsigned char)s[i] == '2')
			tmp[i] = 'c';
		else if((unsigned char)s[i] == '3')
			tmp[i] = 'd';
	}
	tmp[i] = '\0';
	return tmp;
}

/* a function that converts a number from 10 base to 4 base 
without padding the number with zeros */
char *convert_num(int num){
	int i = 0, j;
	int len = 1; /* at least one digit */
	unsigned n = num;
	const unsigned base = 4;
	while(n>=base){
		len++;
		n /= base;
	}
	char *tmp = malloc(len+1);
	if(!tmp){
		return NULL;
	}
	if(num == 0){
		tmp[i++] = '0';
	}
	else{
		while(num>0){
			int digit = num % base;
			tmp[i++] = digit + '0';
			num /= base;
		}
	}
	tmp[i] = '\0';
	/* reverse the order */
	for(j = 0; j<i/2; j++){
		char c = tmp[j];
		tmp[j] = tmp[i-j-1];
		tmp[i-j-1] = c;
	}
	
	return tmp;
}

