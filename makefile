source := src/main.c src/chip8.c src/opcodes.c
test_source := test/test_main.c test/test_chip8.c test/test_opcodes.c src/chip8.c src/opcodes.c
include := includes
flags := -Wall
target := build/chip8
test_target := build/test

.PHONY: all clean test

all:
	gcc $(flags) -o $(target) -I $(include) $(source)
test:
	gcc $(flags) -o $(test_target) -I $(include) -I./tests $(test_source)
	./$(test_target)

clean:
	rm -f $(target) $(test_target)
# gcc -Wall -o build/test -I src/includes src/main.c src/opcodes.c src/chip8.c
