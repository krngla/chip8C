#include <stdio.h>
#include <string.h>
#include "../includes/chip8.h"
#include <stdlib.h>

byte memory[0x1000];
byte V[0x10];
word stack[STACK_SIZE];
byte SP;
word PC;
word I;

byte delay_timer;
byte sound_timer;

line frame_buf[32];
#define PANIC(code) core_dump();exit(code)

void reset_chip8(){
	SP = 0;
	PC = 0;
	I = 0;
	for (int i = 0; i < 0x10; i++)
		V[i] = 0;
	for (int i = 0; i < 0x1000; i++)
		memory[i] = 0;
	for (int i = 0; i < STACK_SIZE; i++)
		stack[i] = 0;
	load_fonts();
}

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
	return stack[--SP];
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
		//printf("%04b\n",sprite.buf[i]);
		line linebuf = (sprite.buf[i] << x);
		//printf("pf:%064lb\n", frame_buf[y+i]);
		frame_buf[y+i] ^= linebuf;
		//printf("lb:%064lb\n", linebuf);
		//printf("fl:%064lb\n", frame_buf[y+i]);
		//printf("cb:%064lb\n", frame_buf[y+i] ^ linebuf);
		if ((frame_buf[y+i] ^ linebuf) != 0x0000 << x){
			V[0xF] = 1;
		}
		else V[0xF] = 0;
	}
}
word get_font_addr(byte ch){
	word index;
	if(ch >= 0x0 && ch <= 0xF){
		index = ch;
	}else {
		PANIC(-3);
	}
	return 0x50 + index * 5;
}

void load_fonts(){
	//0
	memory[0x50] = 0b00001111;
	memory[0x51] = 0b00001001;
	memory[0x52] = 0b00001001;
	memory[0x53] = 0b00001001;
	memory[0x54] = 0b00001111;
	//1
	memory[0x55] = 0b00000010;
	memory[0x56] = 0b00000110;
	memory[0x57] = 0b00000010;
	memory[0x58] = 0b00000010;
	memory[0x59] = 0b00000111;
	//2
	memory[0x5A] = 0b00000110;
	memory[0x5B] = 0b00001001;
	memory[0x5C] = 0b00000010;
	memory[0x5D] = 0b00000100;
	memory[0x5E] = 0b00001111;
	//3
	memory[0x5F] = 0b00001110;
	memory[0x60] = 0b00000001;
	memory[0x61] = 0b00000110;
	memory[0x62] = 0b00000001;
	memory[0x63] = 0b00001110;
	//4
	memory[0x64] = 0b00001001;
	memory[0x65] = 0b00001001;
	memory[0x66] = 0b00001111;
	memory[0x67] = 0b00000001;
	memory[0x68] = 0b00000001;
	//5
	memory[0x69] = 0b00001111;
	memory[0x6A] = 0b00001000;
	memory[0x6B] = 0b00001110;
	memory[0x6C] = 0b00000001;
	memory[0x6D] = 0b00001110;
	//6
	memory[0x6E] = 0b00000111;
	memory[0x6F] = 0b00001000;
	memory[0x70] = 0b00001110;
	memory[0x71] = 0b00001001;
	memory[0x72] = 0b00000110;
	//7
	memory[0x73] = 0b00001111;
	memory[0x74] = 0b00000001;
	memory[0x75] = 0b00000010;
	memory[0x76] = 0b00000010;
	memory[0x77] = 0b00000010;
	//8
	memory[0x78] = 0b00000110;
	memory[0x79] = 0b00001001;
	memory[0x7A] = 0b00000110;
	memory[0x7B] = 0b00001001;
	memory[0x7C] = 0b00000110;
	//9
	memory[0x7D] = 0b00000110;
	memory[0x7E] = 0b00001001;
	memory[0x7F] = 0b00000111;
	memory[0x80] = 0b00000001;
	memory[0x81] = 0b00001110;
	//A
	memory[0x82] = 0b00000110;
	memory[0x83] = 0b00001001;
	memory[0x84] = 0b00001111;
	memory[0x85] = 0b00001001;
	memory[0x86] = 0b00001001;
	//B
	memory[0x87] = 0b00001110;
	memory[0x88] = 0b00001001;
	memory[0x89] = 0b00001110;
	memory[0x8A] = 0b00001001;
	memory[0x8B] = 0b00001110;
	//C
	memory[0x8C] = 0b00000111;
	memory[0x8D] = 0b00001000;
	memory[0x8E] = 0b00001000;
	memory[0x8F] = 0b00001000;
	memory[0x90] = 0b00000111;
	//D
	memory[0x91] = 0b00001110;
	memory[0x92] = 0b00001001;
	memory[0x93] = 0b00001001;
	memory[0x94] = 0b00001001;
	memory[0x95] = 0b00001110;
	//E
	memory[0x96] = 0b00001111;
	memory[0x97] = 0b00001000;
	memory[0x98] = 0b00001111;
	memory[0x99] = 0b00001000;
	memory[0x9A] = 0b00001111;
	//F
	memory[0x9B] = 0b00001111;
	memory[0x9C] = 0b00001000;
	memory[0x9D] = 0b00001110;
	memory[0x9E] = 0b00001000;
	memory[0x9F] = 0b00001000;
}
