main: main.o first_pass.o first_pass_util.o preprocessor.o preprocessor_util.o second_pass.o second_pass_util.o table.o util.o
	gcc -ansi -Wall -pedantic main.o first_pass.o first_pass_util.o preprocessor.o preprocessor_util.o second_pass.o second_pass_util.o table.o util.o -o assembler

main.o: main.c first_pass.h preprocessor.h second_pass.h table.h util.h
	gcc -c -ansi -Wall main.c -o main.o

first_pass.o: first_pass.c first_pass.h table.h util.h
	gcc -c -ansi -Wall first_pass.c -o first_pass.o

first_pass_util.o: first_pass_util.c first_pass.h table.h util.h
	gcc -c -ansi -Wall first_pass_util.c -o first_pass_util.o

preprocessor.o: preprocessor.c preprocessor.h table.h util.h
	gcc -c -ansi -Wall preprocessor.c -o preprocessor.o

preprocessor_util.o: preprocessor_util.c preprocessor.h util.h
	gcc -c -ansi -Wall preprocessor_util.c -o preprocessor_util.o

second_pass.o: second_pass.c second_pass.h table.h util.h
	gcc -c -ansi -Wall second_pass.c -o second_pass.o

second_pass_util.o: second_pass_util.c second_pass.h util.h
	gcc -c -ansi -Wall second_pass_util.c -o second_pass_util.o

table.o: table.c table.h util.h
	gcc -c -ansi -Wall table.c -o table.o

util.o: util.c util.h
	gcc -c -ansi -Wall util.c -o util.o

clean:
	rm -f *.o main

