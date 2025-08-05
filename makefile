source_files := $(wildcard src/*.c)
include := src/includes
flags := -Wall
target := build/test

all:
	gcc $(flags) -o $(target) -I $(include) $(source_files)
# gcc -Wall -o build/test -I src/includes src/main.c src/opcodes.c src/chip8.c
