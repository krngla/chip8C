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
	PC = 0;
	SP = 0;
	return true;
}

int test_opcodes(){
	TEST(test_00E0);
	TEST(test_00EE);
	TEST(test_1NNN);
	TEST(test_2NNN);
	return 0;
}
