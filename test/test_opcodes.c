#include "opcodes.h"
#include "chip8.h"
#include <stdio.h>
#include <stdbool.h>
#include "tests.h"


bool test_00E0(){
	printf("Hello");
	for (int i = 0; i < 32; i++){
		frame_buf[i] = i;
	}
	op_00E0(0);

	bool pass = true;
	for (int i = 0; i < 32; i++){
		if (frame_buf[i] != 0 ){
			pass &= false;
			printf("Line %x == %lx\n", i, frame_buf[i]);
		}
	}
	return pass;
}

//bool test_00EE(){}

int test_opcodes(){
	TEST(test_00E0);
	return 0;
}
