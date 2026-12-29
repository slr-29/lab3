.PHONY: all

all: lab3.exe

lab3.exe: stack.o main.o sort.o timer.o
	gcc stack.o main.o sort.o timer.o -o lab3.exe

stack.o: stack.h stack.c
	gcc -c stack.c

main.o: main.c
	gcc -c main.c

sort.o: sort.h sort.c
	gcc -c sort.c

timer.o: timer.h timer.c
	gcc -c timer.c