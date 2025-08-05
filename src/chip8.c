#include <stdio.h>
#include <string.h>
#include "chip8.h"
#include <stdlib.h>

byte memory[0x1000];
byte V[0xF];
word stack[STACK_SIZE];
byte SP;
byte PC;
word I;

byte delay_timer;
byte sound_timer;

line frame_buf[32];
#define PANIC(code) core_dump();exit(code)
void core_dump(){
	FILE * outfile = fopen("./coredump","w");
	fprintf(outfile,"Memory:\n");
	for (int i = 0; i < 0x80; i++){
		for (int j = 0; j < 0x20; j ++){
			fprintf(outfile, "%2c",(char)memory[0x20*i + j]);
		}
		fprintf(outfile,"\n");
	}
	fprintf(outfile,"\n");
	fprintf(outfile, "V registers:\n");
	for (int i = 0; i < 0xF; i++){
		fprintf(outfile, "V[%x]:\t%x\n", i, V[i]);
	}
	fprintf(outfile,"\n");
	fprintf(outfile,"Stack: (SP:%i)\n",SP);
	for (int i = 0; i < STACK_SIZE;i++) {
		fprintf(outfile,"%2i: %x\n", i, stack[i]);
	}
	fprintf(outfile,"\n");
	fprintf(outfile,"PC: 0x%x,(%i)\n",PC,PC);
	fprintf(outfile,"I : 0x%x, (%i)\n", I, I);
	fprintf(outfile,"delay_timer: %i\n", delay_timer);
	fprintf(outfile,"sound_timer: %i\n", sound_timer);
	fprintf(outfile,"Frame_buf:\n");
	for (int i = 0; i < 32; i++){
		fprintf(outfile, "%064lb\n", frame_buf[i]);
	}
	fclose(outfile);
}

void push_stack(word address){
	if (SP == STACK_SIZE){
		printf("Stack overflow! core dumped\n");
		PANIC(-1);
	}
	stack[SP++] = address;
}

word pop_stack(){
	if (SP == 0){
		printf("Stack underflow! core dumped\n");
		PANIC(-2);
	}
	return stack[SP--];
}
void print_line(int line){
#ifdef DEBUG
	printf("Line %x == %lx ", i, frame_buf[i]);
#endif
}
void print_display(){
	for (int i = 0; i < 32; i++){
		print_line(i);
	}
}
void clear_display(){
	print_display();
	memset(frame_buf, 0, sizeof(frame_buf));
	print_display();
}

void draw_sprite(byte x, byte y, Sprite sprite){
	for (int i = 0; i < sprite.height; i++){
		frame_buf[y] ^= sprite.buf[i] << x;
		if ((frame_buf[y] & (sprite.buf[i] << x)) != 0xFFFF << x){
			V[0xF] = 1;
		}
	}
}
