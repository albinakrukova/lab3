lab3.exe: main.o input.o program.o operations.o
	gcc main.o input.o program.o operations.o -o lab3.exe

main.o: main.c lab3.h
	gcc -Wall -Wextra -fexec-charset=cp866 -c main.c

input.o: input.c lab3.h
	gcc -Wall -Wextra -fexec-charset=cp866 -c input.c

program.o: program.c lab3.h
	gcc -Wall -Wextra -fexec-charset=cp866 -c program.c

operations.o: operations.c lab3.h
	gcc -Wall -Wextra -fexec-charset=cp866 -c operations.c

run:
	./lab3.exe

clean:
	del /Q *.o lab3.exe