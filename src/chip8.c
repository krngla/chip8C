#include <stdio.h>
#include <string.h>
#include "chip8.h"

byte memory[0x1000];
byte V[0xF];
const byte STACK_SIZE = 0xF;
word stack[STACK_SIZE];
byte SP;

byte delay_timer;
byte sound_timer;

line frame_buf[32];

byte PC;
word I;

void push_stack(word address){
	if (SP == STACK_SIZE){
		printf("Stack overflow!\n");
		return;
	}
	stack[SP++] = address;
}

word pop_stack(){
	if (SP == 0){
		printf("Stack underflow!\n");
		return 0;
	}
	return stack[SP--];
}

void clear_display(){
	memset(frame_buf, 0, sizeof(frame_buf))
}

void draw_sprite(byte x, byte y, Sprite sprite){
	for (int i = 0; i > sprite.height; i++){
		screen_buf[y] ^= sprite.buf[i] << x;
		if ((screen_buf[y] && sprite.buf[i] << x) != 0xFFFF << x){
			V[F] = 1;
		}
	}
}
