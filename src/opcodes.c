#include "../includes/opcodes.h"
#include "../includes/chip8.h"
#include <stdlib.h>

void op_noop(word code){
	PC++;
}

//0x0nnn
void op_00E0(word code){
	clear_display();
	PC++;
}
void op_00EE(word code){
	PC = pop_stack();
}
//0x1nnn
void op_1NNN(word code){
	PC = code;
}
//0x2nnn
void op_2NNN(word code){
	push_stack(PC);
	PC = code;
}
//0x3nnn
void op_3XNN(word code){
	byte X = (code & 0xF00) >> 8;
	byte NN = (code & 0xFF);
	if(V[X] == NN){
		PC++;
	}
	PC++;
}
//0x4nnn
void op_4XNN(word code){
	byte X = (code & 0xF00) >> 8;
	byte NN = (code & 0xFF);
	if(V[X] != NN){
		PC++;
	}
	PC++;
}
//0x5nnn
void op_5XY0(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	if(V[X] == V[Y]){
		PC++;
	}
	PC++;
}
//0x6nnn
void op_6XNN(word code){
	byte X = (code & 0xF00) >> 8;
	byte NN = (code & 0xFF);
	V[X] = NN;
	PC++;
}
//0x7nnn
void op_7XNN(word code){
	byte X = (code & 0xF00) >> 8;
	byte NN = (code & 0xFF);
	V[X] += NN;
	PC++;
}
//0x8nnn
void op_8XY0(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	V[X] = V[Y];
	PC++;
}
void op_8XY1(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	V[X] |= V[Y];
	PC++;
}
void op_8XY2(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	V[X] &= V[Y];
	PC++;
}
void op_8XY3(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	V[X] ^= V[Y];
	PC++;
}
void op_8XY4(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	if (V[Y] > 0xFF - V[X]) {
		V[0xF] = 1;
	} else {
		V[0xF] = 0;
	}
	V[X] += V[Y];
	PC++;
}
void op_8XY5(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	if (V[Y] > V[X]) {
		V[0xF] = 0;
	} else {
		V[0xF] = 1;
	}
	V[X] -= V[Y];
	PC++;
}
void op_8XY6(word code){
	byte X = (code & 0xF00) >> 8;
	V[0xF] = V[X] & 0x01;
	V[X] >>= 1;
	PC++;
}
void op_8XY7(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	V[X] = (V[Y] - V[X]);
	if (V[X] > V[Y]) {
		V[0xF] = 0;
	} else {
		V[0xF] = 1;
	}
	PC++;
}
void op_8XYE(word code){
	byte X = (code & 0xF00) >> 8;
	V[0xF] = (V[X] & 0x80) >> 7;
	V[X] <<= 1;
	PC++;
}
//0x9nnn
void op_9XY0(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	if (V[X] != V[Y]){
		PC++;
	}
	PC++;
}
//0xAnnn
void op_ANNN(word code){
	I = code;
	PC++;
}
//0xBnnn
void op_BNNN(word code){
	PC = V[0] + code;
}
//0xCnnn
void op_CXNN(word code){
	byte X = (code & 0xF00) >> 8;
	byte NN = (code & 0xFF);
	int random = rand();
	V[X] = (random %	0xFF) & NN;
	PC++;
}

//0xDnnn
void op_DXYN(word code){
	byte X = (code & 0xF00) >> 8;
	byte Y = (code & 0xF0) >> 4;
	byte N = (code & 0xF);
	byte x = V[X];
	byte y = V[Y];

	Sprite sprite;
	sprite.height = N;
	//printf("X=%X,x=%X, Y=%X, y=%X, N= %X\n", X, x, Y, y, N);
	for (int i = 0; i < N; i++){
		//printf("%08b\n", memory[I+i]);
		sprite.buf[i] = memory[I+i];
	}

	draw_sprite(x, y, sprite);
	PC++;
}
//0xEnnn
void op_EX9E(word code){
	//TODO:implement EX9E
}
void op_EXA1(word code){
	//TODO:implement EX9E
}
//0xFnnn
void op_FX07(word code){
	byte X = (code & 0xF00) >> 8;
	V[X] = delay_timer;
	PC++;
}
void op_FX0A(word code){
	//TODO:implement EX9E
}
void op_FX15(word code){
	byte X = (code & 0xF00) >> 8;
	delay_timer = V[X];
	PC++;
}
void op_FX18(word code){
	byte X = (code & 0xF00) >> 8;
	sound_timer = V[X];
	PC++;
}
void op_FX1E(word code){
	byte X = (code & 0xF00) >> 8;
	I += V[X];
	PC++;
}
const int FONT_ADDR = 0x50;

void op_FX29(word code){
	byte X = (code & 0xF00) >> 8;
	I = get_font_addr(V[X]);
}
void op_FX33(word code){}
void op_FX55(word code){}
void op_FX65(word code){}
