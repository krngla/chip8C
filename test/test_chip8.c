#include "tests.h"
#include "../includes/chip8.h"
#include <stdio.h>
#include <stdbool.h>
/*
typedef uint8_t byte;
typedef uint16_t word;
typedef uint64_t line;

typedef struct sprite{
	byte height;
	byte buf[15];
}Sprite;

#define STACK_SIZE 0xF
extern byte memory[0x1000];
extern byte V[0xF];
extern word stack[STACK_SIZE];
extern byte SP;

extern byte delay_timer;
extern byte sound_timer;

extern line frame_buf[32];

extern byte PC;
extern word I;

void push_stack(word address);
word pop_stack();
void clear_display();
void draw_sprite(byte x, byte y, Sprite sprite);
*/

bool test_reset_chip8(){
	SP = 0xDE;
	PC = 0xDEAD;
	I = 0xBE;
	for (int i = 0; i < 0x10; i++)
		V[i] = 0xDE;
	for (int i = 0; i < 0x1000; i++)
		memory[i] = 0xBE;
	for (int i = 0; i < STACK_SIZE; i++)
		stack[i] = 0xDEAD;

	reset_chip8();
	for (int i = 0; i < 0x10; i++)
		if (V[i] != 0){
			printf("Failed to reset V[0x%X], want: 0, got %i\n", i, V[i]);
			return false;
		}
	for (int i = 0x200; i < 0x1000; i++)
		if (memory[i] != 0){
			printf("Failed to reset memory[0x%X], want: 0, got %i\n", i, memory[i]);
			return false;
		}
	for (int i = 0; i < STACK_SIZE; i++)
		if (stack[i] != 0){
			printf("Failed to reset stack[0x%X], want: 0, got %i\n", i, stack[i]);
			return false;
		}
	return true;
}

bool test_push_stack(){
	for(int i = 0; i < 0xF; i++){
		//printf("Stack[%i]: %i\n", i, stack[i]);
	}
	push_stack(123);
	for(int i = 0; i < 0xF; i++){
		//printf("Stack[%i]: %i\n",i ,stack[i]);
	}
	if(stack[0] != 123){
		return false;
	}
	for(int i = 1; i < 0xF; i++){
		push_stack(i);
	}
	bool passed = true;
	for(int i = 1; i < 0xF; i++){
		if(stack[i] != i){
			printf("push, stack[%i]:\t%i\n", i, stack[i]);
			passed &= false;
		}
	}
	if(SP != 0xF){
		printf("SP: %x\n", SP);
		passed &= false;
	}

	return passed;
}

bool test_pop_stack(){
	for(int i = 0; i < 0xF; i++){
		//printf("Stack[0x%X]: 0x%X\n", i, stack[i]);
	}
	bool passed = true;
	word buf;
	while (SP > 1){
		buf = pop_stack();
		if(buf != SP){
			printf("bad1, stack[0x%X]: 0x%X\n", SP, buf);
			passed &= false;
		}
	}

	if(SP != 0x1){
		printf("SP: %x\n", SP);
		passed &= false;
	}
	buf = pop_stack();
	if(buf != 123){
		printf("pop, stack[%i]:\t%i\n", 0, buf);
		passed &= false;
	}
	if(SP != 0){
		printf("SP: %x\n", SP);
		passed &= false;
	}

	return passed;
}

bool test_clear_display(){
	for (int i = 0; i < 32; i++){
		frame_buf[i] = i;
	}
	clear_display();
	for (int i = 0; i < 32; i++){
		if (frame_buf[i] != 0){
			printf("Failed to clear screen\n");
			return false;
		}
	}
	return true;
}

bool test_get_font_addr(){
	byte addr;
	byte want[0x10] = {
		0x50, 0x55, 0x5A, 0x5F, 0x64, 0x69, 0x6E,
		0x73, 0x78, 0x7D, 0x82, 0x87, 0x8C, 0x91,
		0x96, 0x9B
	};
	bool passed = true;
	for (int i = 0; i <= 0xF; i++){
		addr = get_font_addr(i);
		if (addr != want[i]){
			printf("Unexpected value, want: 0x%X, got: 0x%X\n", want[i], addr);
			passed = false;
		}
	}
	return passed;
}

int test_chip8(){
	core_dump();
	TEST(test_reset_chip8);
	TEST(test_push_stack);
	TEST(test_pop_stack);
	TEST(test_clear_display);
	load_fonts();
	TEST(test_get_font_addr);
	for (int i = 0x50; i <= 0x100; i++){
	//	printf("%08b\n", memory[i]);
	}
	core_dump();
	return 0;
}
