#include <stdio.h>
#include <stdbool.h>
#include "../includes/chip8.h"
#include "../includes/opcodes.h"


word decode(word code) {
	word first = (code & 0xF000) >> 12;
	word rest = (code & 0xFFF);
	switch(first){
		case 0x0:
			switch(rest & 0x00F){
				case 0x0:
					op_00E0(0);
					break;
				case 0xE:
					op_00EE(0);
					break;
				default:
					op_noop(0);
					break;
			}
			break;
		case 0x1:
			op_1NNN(rest);
			break;
		case 0x2:
			op_2NNN(rest);
			break;
		case 0x3:
			op_3XNN(rest);
			break;
		case 0x4:
			op_4XNN(rest);
			break;
		case 0x5:
			op_5XY0(rest);
			break;
		case 0x6:
			op_6XNN(rest);
			break;
		case 0x7:
			op_7XNN(rest);
			break;
		case 0x8:
			switch(rest & 0x00F){
				case 0x0:
					op_8XY0(rest);
					break;
				case 0x1:
					op_8XY1(rest);
					break;
				case 0x2:
					op_8XY2(rest);
					break;
				case 0x3:
					op_8XY3(rest);
					break;
				case 0x4:
					op_8XY4(rest);
					break;
				case 0x5:
					op_8XY5(rest);
					break;
				case 0x6:
					op_8XY6(rest);
					break;
				case 0x7:
					op_8XY7(rest);
					break;
				case 0xE:
					op_8XYE(rest);
					break;
				default:
					op_noop(0);
			}
			break;
		case 0x9:
			op_9XY0(rest);
			break;
		case 0xA:
			op_ANNN(rest);
			break;
		case 0xB:
			op_BNNN(rest);
			break;
		case 0xC:
			op_CXNN(rest);
			break;
		case 0xD:
			op_DXYN(rest);
			break;
		case 0xE:
			switch(rest & 0xFF){
				case 0x9E:
					op_EX9E(rest);
					break;
				case 0xA1:
					op_EXA1(rest);
					break;
				default:
					op_noop(0);
			}
			break;
		case 0xF:
			switch(rest & 0xFF){
				case 0x07:
					op_FX07(rest);
					break;
				case 0x0A:
					op_FX0A(rest);
					break;
				case 0x15:
					op_FX15(rest);
					break;
				case 0x18:
					op_FX18(rest);
					break;
				case 0x1E:
					op_FX1E(rest);
					break;
				case 0x29:
					op_FX29(rest);
					break;
				case 0x33:
					op_FX33(rest);
					break;
				case 0x55:
					op_FX55(rest);
					break;
				case 0x65:
					op_FX65(rest);
					break;
				default:
					op_noop(0);
			}
			break;
		default:
			op_noop(0);
	}
	return first;
}

void test_decode(){
	word test = 0x1234;
	word got = decode(test);
	if (got != 0x1){
		printf("Faile test %x, got %x\n", test, got);
	}
	test = 0xA234;
	got = decode(test);
	if (got != 0xA){
		printf("Faile test %x, got %x\n", test, got);
	}
	test = 0x0000;
	got = decode(test);
	if (got != 0x0){
		printf("Faile test %x, got %x\n", test, got);
	}
}


int main(int argc, char** argv) {
	printf("Hello, world!\n");
	test_decode();
}
