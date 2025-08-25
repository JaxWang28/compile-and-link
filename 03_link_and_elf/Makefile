link: assemble
	gcc -O0 main.o add.o -o main.out

assemble: compile
	gcc -O0 -c main.s -o main.o
	gcc -O0 -c add.s -o add.o

compile: preprocess
	gcc -O0 -S main.i -o main.s
	gcc -O0 -S add.i -o add.s

preprocess:
	gcc -O0 -E main.c -o main.i
	gcc -O0 -E add.c -o add.i

clean:
	rm *.s *.i *.o *.out

