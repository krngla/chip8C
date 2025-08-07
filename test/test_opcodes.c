#include "opcodes.h"
#include "chip8.h"
#include <stdio.h>
#include <stdbool.h>
#include "tests.h"


bool test_00E0(){
	for (int i = 0; i < 32; i++){
		frame_buf[i] = i;
	}
	op_00E0(0);

	bool passed = true;
	for (int i = 0; i < 32; i++){
		if (frame_buf[i] != 0 ){
			passed &= false;
			printf("Line %x == %lx\n", i, frame_buf[i]);
		}
	}
	return passed;
}

//bool test_00EE(){}
bool test_00EE(){
	push_stack(123);
	op_00EE(0);
	bool passed = true;
	if (SP != 0){
		printf("Unexpected SP, want: 0x%X, got 0x%X\n", 0, SP);
		passed = false;
	}
	if (PC != 123){
		printf("Unexpected PC, want: 0x%X, got 0x%X\n", 123, PC);
		passed = false;
	}
	push_stack(11);
	push_stack(22);
	push_stack(33);
	push_stack(44);
	if (SP != 4){
		printf("Unexpected SP, want: 0x%X, got 0x%X\n", 0, SP);
		passed = false;
	}
	op_00EE(0);
	if (SP != 3){
		printf("Unexpected SP, want: 0x%X, got 0x%X\n", 3, SP);
		passed = false;
	}
	if (PC != 44){
		printf("Unexpected PC, want: 0x%X, got 0x%X\n", 44, PC);
		passed = false;
	}
	return passed;
}

bool test_1NNN(){
	PC = 0;
	bool passed = true;
	word want[7] = {0x123,0x234,0x345,0x456,0x567,0x678,0x789};
	for (int i = 0; i < 7; i++){
		op_1NNN(want[i]);
		if (PC!= want[i]){
			printf("Unexpected PC, want: 0x%X, got 0x%X\n", want[i], PC);
			passed = false;
		}
	}
	return passed;
}

bool test_2NNN(){
	PC = 0;
	SP = 0;
	bool passed = true;
	word want[7] = {0x123,0x234,0x345,0x456,0x567,0x678,0x789};
	for (int i = 0; i < 7; i++){
		op_2NNN(want[i]);
		if (PC!= want[i]){
			printf("Unexpected PC, want: 0x%X, got 0x%X\n", want[i], PC);
			passed = false;
		}
		if (SP != i+1){
			printf("Unexpected SP, want: 0x%X, got 0x%X\n", i+1, SP);
			passed = false;
		}
		if (stack[i] == want[i]){
			printf("Unexpected stack value, want: 0x%X, got 0x%X\n", want[i], stack[i]);
			passed = false;
		}
	}
	return passed;
}

bool test_3XNN(){
	reset_chip8();
	PC = 10;
	V[2] = 10;
	V[3] = 0x20;
	op_3XNN(0x20A);
	if (PC != 12){
		printf("Unexpected PC, want: %d, got: %d\n", 12, PC);
		return false;
	}
	op_3XNN(0x209);
	if (PC != 13){
		printf("Unexpected PC, want: %d, got: %d\n", 13, PC);
		return false;
	}
	op_3XNN(0x20B);
	if (PC != 14){
		printf("Unexpected PC, want: %d, got: %d\n", 14, PC);
		return false;
	}
	op_3XNN(0x320);
	if (PC != 16){
		printf("Unexpected PC, want: %d, got: %d\n", 16, PC);
		return false;
	}
	return true;
}

bool test_4XNN(){
	reset_chip8();
	PC = 10;
	V[2] = 10;
	V[3] = 0x20;
	word input[4] = {0x20A, 0x209, 0x20B, 0x320};
	word want[4] = {11,13,15,16};
	for (int i = 0; i < 4; i++){
		op_4XNN(input[i]);
		if (PC != want[i]){
			printf("Unexpected PC, want: %d, got: %d\n", want[i], PC);
			return false;
		}
	}
	return true;
}

bool test_5XY0(){
	reset_chip8();
	PC = 10;
	V[2] = 0x33;
	word input[5] = {0x32,0x34,0x33,0x23,0x43};
	word want[5] = {11,12,14,15,16};
	for (int i = 0; i < 5; i++){
		V[3] = input[i];
		op_5XY0(0x230);
		if (PC != want[i]){
			printf("Unexpected PC, want: %d, got: %d\n", want[i], PC);
			return false;
		}
	}
	return true;
}

bool test_6XNN(){
	reset_chip8();
	word input[5] = {0x132,0x134,0x233,0x323,0x443};
	word reg[5] = {1,1,2,3,4};
	word want[5] = {0x32,0x34,0x33,0x23,0x43};
	for (int i = 0; i < 5; i++){
		op_6XNN(input[i]);
		if(V[reg[i]] != want[i]){
			printf("Unexpected V[%X], want: %d, got: %d\n",reg[i], want[i], V[reg[i]]);
			return false;
		}
	}
	return true;
}

bool test_7XNN(){
	reset_chip8();
	word input[5] = {0x110,0x112,0x109,0x120,0x140};
	word want[5] = {0x10,0x22,0x2B,0x4B,0x8B};
	for (int i = 0; i < 5; i++){
		op_7XNN(input[i]);
		if(V[1] != want[i]){
			printf("Unexpected V[1], want: %d, got: %d\n", want[i], V[1]);
			return false;
		}
	}
	return true;

}

int test_opcodes(){
	TEST(test_00E0);
	TEST(test_00EE);
	TEST(test_1NNN);
	TEST(test_2NNN);
	TEST(test_3XNN);
	TEST(test_4XNN);
	TEST(test_5XY0);
	TEST(test_6XNN);
	TEST(test_7XNN);
	return 0;
}
