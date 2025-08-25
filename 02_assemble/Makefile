assemble:compile
	gcc -O0 -c main.s -o main.o

compile: preprocess	
	gcc -O0 -S main.i -o main.s

preprocess:
	gcc -O0 -E main.c -o main.i


clean:
	rm *.i *.s *.o
