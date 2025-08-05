#include "tests.h"
#include "chip8.h"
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
bool test_push_stack(){
	printf("SP: %i\n", SP);
	for(int i = 0; i < 0xF; i++){
		//printf("Stack[%i]: %i\n", i, stack[i]);
	}
	push_stack(123);
	printf("SP: %i\n", SP);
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
			printf("stack[%i]:\t%i\n", i, stack[i]);
			passed &= false;
		}
	}
	if(SP != 0xF){
		printf("SP: %x\n", SP);
		passed &= false;
	}
	push_stack(321);
	if(SP != 0xF){
		printf("SP: %x\n", SP);
		passed &= false;
	}

	return passed;
}

int test_chip8(){
	core_dump();
	TEST(test_push_stack);
	return 0;
}
