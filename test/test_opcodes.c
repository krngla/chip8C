#include "../includes/chip8.h"
#include "../includes/opcodes.h"
#include "tests.h"
#include <stdbool.h>
#include <stdio.h>

bool test_00E0() {
  for (int i = 0; i < 32; i++) {
    frame_buf[i] = i;
  }
  op_00E0(0);

  bool passed = true;
  for (int i = 0; i < 32; i++) {
    if (frame_buf[i] != 0) {
      passed &= false;
      printf("Line %x == %lx\n", i, frame_buf[i]);
    }
  }
  return passed;
}

// bool test_00EE(){}
bool test_00EE() {
  push_stack(123);
  op_00EE(0);
  bool passed = true;
  if (SP != 0) {
    printf("Unexpected SP, want: 0x%X, got 0x%X\n", 0, SP);
    passed = false;
  }
  if (PC != 123) {
    printf("Unexpected PC, want: 0x%X, got 0x%X\n", 123, PC);
    passed = false;
  }
  push_stack(11);
  push_stack(22);
  push_stack(33);
  push_stack(44);
  if (SP != 4) {
    printf("Unexpected SP, want: 0x%X, got 0x%X\n", 0, SP);
    passed = false;
  }
  op_00EE(0);
  if (SP != 3) {
    printf("Unexpected SP, want: 0x%X, got 0x%X\n", 3, SP);
    passed = false;
  }
  if (PC != 44) {
    printf("Unexpected PC, want: 0x%X, got 0x%X\n", 44, PC);
    passed = false;
  }
  return passed;
}

bool test_1NNN() {
  PC = 0;
  bool passed = true;
  word want[7] = {0x123, 0x234, 0x345, 0x456, 0x567, 0x678, 0x789};
  for (int i = 0; i < 7; i++) {
    op_1NNN(want[i]);
    if (PC != want[i]) {
      printf("Unexpected PC, want: 0x%X, got 0x%X\n", want[i], PC);
      passed = false;
    }
  }
  return passed;
}

bool test_2NNN() {
  PC = 0;
  SP = 0;
  bool passed = true;
  word want[7] = {0x123, 0x234, 0x345, 0x456, 0x567, 0x678, 0x789};
  for (int i = 0; i < 7; i++) {
    op_2NNN(want[i]);
    if (PC != want[i]) {
      printf("Unexpected PC, want: 0x%X, got 0x%X\n", want[i], PC);
      passed = false;
    }
    if (SP != i + 1) {
      printf("Unexpected SP, want: 0x%X, got 0x%X\n", i + 1, SP);
      passed = false;
    }
    if (stack[i] == want[i]) {
      printf("Unexpected stack value, want: 0x%X, got 0x%X\n", want[i],
             stack[i]);
      passed = false;
    }
  }
  return passed;
}

bool test_3XNN() {
  reset_chip8();
  PC = 10;
  V[2] = 10;
  V[3] = 0x20;
  op_3XNN(0x20A);
  if (PC != 12) {
    printf("Unexpected PC, want: %d, got: %d\n", 12, PC);
    return false;
  }
  op_3XNN(0x209);
  if (PC != 13) {
    printf("Unexpected PC, want: %d, got: %d\n", 13, PC);
    return false;
  }
  op_3XNN(0x20B);
  if (PC != 14) {
    printf("Unexpected PC, want: %d, got: %d\n", 14, PC);
    return false;
  }
  op_3XNN(0x320);
  if (PC != 16) {
    printf("Unexpected PC, want: %d, got: %d\n", 16, PC);
    return false;
  }
  return true;
}

bool test_4XNN() {
  reset_chip8();
  PC = 10;
  V[2] = 10;
  V[3] = 0x20;
  word input[4] = {0x20A, 0x209, 0x20B, 0x320};
  word want[4] = {11, 13, 15, 16};
  for (int i = 0; i < 4; i++) {
    op_4XNN(input[i]);
    if (PC != want[i]) {
      printf("Unexpected PC, want: %d, got: %d\n", want[i], PC);
      return false;
    }
  }
  return true;
}

bool test_5XY0() {
  reset_chip8();
  PC = 10;
  V[2] = 0x33;
  word input[5] = {0x32, 0x34, 0x33, 0x23, 0x43};
  word want[5] = {11, 12, 14, 15, 16};
  for (int i = 0; i < 5; i++) {
    V[3] = input[i];
    op_5XY0(0x230);
    if (PC != want[i]) {
      printf("Unexpected PC, want: %d, got: %d\n", want[i], PC);
      return false;
    }
  }
  return true;
}

bool test_6XNN() {
  reset_chip8();
  word input[5] = {0x132, 0x134, 0x233, 0x323, 0x443};
  word reg[5] = {1, 1, 2, 3, 4};
  word want[5] = {0x32, 0x34, 0x33, 0x23, 0x43};
  for (int i = 0; i < 5; i++) {
    op_6XNN(input[i]);
    if (V[reg[i]] != want[i]) {
      printf("Unexpected V[%X], want: %d, got: %d\n", reg[i], want[i],
             V[reg[i]]);
      return false;
    }
  }
  return true;
}

bool test_7XNN() {
  reset_chip8();
  word input[5] = {0x110, 0x112, 0x109, 0x120, 0x140};
  word want[5] = {0x10, 0x22, 0x2B, 0x4B, 0x8B};
  for (int i = 0; i < 5; i++) {
    op_7XNN(input[i]);
    if (V[1] != want[i]) {
      printf("Unexpected V[1], want: %d, got: %d\n", want[i], V[1]);
      return false;
    }
  }
  return true;
}

bool test_8XY0() {
	reset_chip8();
	for (int i = 0; i < 0x10; i++) {
		byte X = i;
		byte Y = (i + 1 ) % 0x10;
		V[Y] = 0x55;
		word opcode = ((X << 8) + (Y <<4));
		op_8XY0(opcode);
		if (V[X] != 0x55){
			printf("Unexpected V[Y] value, want: 0x%X, got: 0x%X\n", 0x55, V[Y]);
			return false;
		}
		V[X] = 0x00;
		V[Y] = 0x00;
	}
	return true;
}

bool test_8XY1() {
	reset_chip8();
	for (int i = 0; i < 0x10; i++) {
		byte X = i;
		byte Y = (i + 1 ) % 0x10;
		V[X] = 0xAA;
		V[Y] = 0x55;
		word opcode = ((X << 8) + (Y <<4));
		op_8XY1(opcode);
		if (V[X] != 0xFF){
			printf("Unexpected V[Y] value, want: 0x%X, got: 0x%X\n", 0xFF, V[X]);
			return false;
		}
		V[X] = 0x00;
		V[Y] = 0x00;
	}
	return true;
}

bool test_8XY2() {
	reset_chip8();
	for (int i = 0; i < 0x10; i++) {
		byte X = i;
		byte Y = (i + 1 ) % 0x10;
		V[X] = 0xAA;
		V[Y] = 0xA5;
		word opcode = ((X << 8) + (Y <<4));
		op_8XY2(opcode);
		if (V[X] != 0xA0){
			printf("Unexpected V[Y] value, want: 0x%X, got: 0x%X\n", 0xA0, V[X]);
			return false;
		}
		V[X] = 0x00;
		V[Y] = 0x00;
	}
	return true;
}

bool test_8XY3() {
	reset_chip8();
	for (int i = 0; i < 0x10; i++) {
		byte X = i;
		byte Y = (i + 1 ) % 0x10;
		V[X] = 0xAA;
		V[Y] = 0xA5;
		word opcode = ((X << 8) + (Y <<4));
		op_8XY3(opcode);
		if (V[X] != 0x0F){
			printf("Unexpected V[Y] value, want: 0x%X, got: 0x%X\n", 0x0F, V[X]);
			return false;
		}
		V[X] = 0x00;
		V[Y] = 0x00;
	}
	return true;
}

bool test_8XY4() {
	reset_chip8();
	for (int i = 0; i < 0xF; i++) {
		byte X = i;
		byte Y = (i + 1 ) % 0xF;
		word opcode = ((X << 8) + (Y <<4));
		V[X] = 0x0A;
		V[Y] = 0x0A;
		op_8XY4(opcode);
		if (V[X] != 0x14){
			printf("V[%X]:V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x14, V[X]);
			return false;
		}
		if (V[0xF] != 0x00){
			printf("V[%X]:V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x00, V[0xF]);
			return false;
		}
		V[X] = 0xF0;
		V[Y] = 0x11;
		op_8XY4(opcode);
		if (V[X] != 0x01){
			printf("V[%X]:V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x01, V[X]);
			return false;
		}
		if (V[0xF] != 0x01){
			printf("V[%X]:V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x01, V[0xF]);
			return false;
		}
		V[X] = 0x00;
		V[Y] = 0x00;
	}
	return true;
}

bool test_8XY5() {
	reset_chip8();
	for (int i = 0; i < 0xF; i++) {
		byte X = i;
		byte Y = (i + 1 ) % 0xF;
		word opcode = ((X << 8) + (Y <<4));
		V[X] = 0x0B;
		V[Y] = 0x0A;
		op_8XY5(opcode);
		if (V[X] != 0x01){
			printf("V[%X]:V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x01, V[X]);
			return false;
		}
		if (V[0xF] != 0x01){
			printf("V[%X]:V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x01, V[0xF]);
			return false;
		}
		V[X] = 0x10;
		V[Y] = 0x11;
		op_8XY5(opcode);
		if (V[X] != 0xFF){
			printf("V[%X]:V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0xFF, V[X]);
			return false;
		}
		if (V[0xF] != 0x00){
			printf("V[%X]:V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x00, V[0xF]);
			return false;
		}
		V[X] = 0x00;
		V[Y] = 0x00;
	}
	return true;
}

bool test_8XY6() {
	reset_chip8();
	for (int i = 0; i < 0xF; i++) {
		byte X = i;
		word opcode = X << 8;
		V[X] = 0xAA;
		op_8XY6(opcode);
		if (V[X] != 0x55){
			printf("V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, 0x55, V[X]);
			return false;
		}
		if (V[0xF] != 0x00){
			printf("V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, 0x00, V[0xF]);
			return false;
		}
		op_8XY6(opcode);
		if (V[X] != 0x2A){
			printf("V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, 0x2A, V[X]);
			return false;
		}
		if (V[0xF] != 0x01){
			printf("V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, 0x01, V[0xF]);
			return false;
		}
		V[X] = 0x00;
	}
	return true;
}

bool test_8XY7() {
	reset_chip8();
	for (int i = 0; i < 0xF; i++) {
		byte X = i;
		byte Y = (i + 1 ) % 0xF;
		word opcode = ((X << 8) + (Y <<4));
		V[X] = 0xA;
		V[Y] = 0xAA;
		op_8XY7(opcode);
		if (V[X] != 0xA0){
			printf("V[%X]:V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0xA0, V[X]);
			return false;
		}
		if (V[0xF] != 0x01){
			printf("V[%X]:V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x01, V[0xF]);
			return false;
		}
		V[X] = 0x11;
		V[Y] = 0x10;
		op_8XY7(opcode);
		if (V[X] != 0xFF){
			printf("V[%X]:V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0xFF, V[X]);
			return false;
		}
		if (V[0xF] != 0x00){
			printf("V[%X]:V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, Y, 0x00, V[0xF]);
			return false;
		}
		V[X] = 0x00;
		V[Y] = 0x00;
	}
	return true;
}

bool test_8XYE() {
	reset_chip8();
	for (int i = 0; i < 0xF; i++) {
		byte X = i;
		word opcode = X << 8;
		V[X] = 0x55;
		op_8XYE(opcode);
		if (V[X] != 0xAA){
			printf("V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, 0xAA, V[X]);
			return false;
		}
		if (V[0xF] != 0x00){
			printf("V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, 0x00, V[0xF]);
			return false;
		}
		op_8XYE(opcode);
		if (V[X] != 0x54){
			printf("V[%X],Unexpected V[X] value, want: 0x%X, got: 0x%X\n",
					X, 0x54, V[X]);
			return false;
		}
		if (V[0xF] != 0x01){
			printf("V[%X],Unexpected V[F] value, want: 0x%X, got: 0x%X\n",
					X, 0x01, V[0xF]);
			return false;
		}
		V[X] = 0x00;
	}
	return true;
}

bool test_ANNN(){
	reset_chip8();
	for (int i = 0; i < 0x1000; i++) {
		op_ANNN(i);
		if (I != i){
			printf("Unexpected I value, want: 0x%X, got: 0x%X\n",
					i, I);
			return false;
		}
	}
	return true;
}

bool test_BNNN(){
	reset_chip8();
	V[0] = 50;
	for (int i = 0x200; i < 0xE50; i++){
		op_BNNN(i);
		if (PC != 50 + i){
			printf("(0x%03X) Unexpected PC value, want: 0x%X, got: 0x%X\n",
					i, 50+i, PC);
			return false;
		}
	}
	return true;
}

bool test_CXNN(){
	byte last = 0x10;
	byte collisions = 0;
	for (int i = 0; i < 100; i++ ){
		op_CXNN(0x10F);
		if (V[1] > 0x10){
			printf("Random value out of range: 0x10 < 0x%02X\n", V[1]);
			return false;
		}
		if (V[1] == last){
			collisions++;
		}
		if (collisions == 10){
			printf("Many collisions, got 10, sus\n");
			return false;
		}
		last = V[1];
	}
	return true;
}

//idonno just gonna test for collisions
bool test_DXYN(){
	reset_chip8();
	I = get_font_addr(0xa);
	//printf("0x%X\n", I);
	V[1] = 5;
	V[2] = 5;
	op_DXYN(0x125);
	for(int i = 0; i < 32; i++){
		//printf("%064lb\n", frame_buf[i]);
		//printf("%016lX\n", frame_buf[i]);
	}
	if (V[0xF] == 1){
		printf("Unexpected collision\n");
		return false;
	}
	I = get_font_addr(0xb);
	//printf("0x%X\n", I);
	V[1] = 23;
	V[2] = 15;
	op_DXYN(0x125);
	for(int i = 0; i < 32; i++){
		//printf("%064lb\n", frame_buf[i]);
		//printf("%016lX\n", frame_buf[i]);
	}
	if (V[0xF] == 1){
		printf("Unexpected collision\n");
		return false;
	}
	V[1] = 25;
	op_DXYN(0x125);
	if (V[0xF] == 0){
		printf("Unexpected collision\n");
		return false;
	}
	for(int i = 0; i < 32; i++){
		//printf("%064lb\n", frame_buf[i]);
		//printf("%016lX\n", frame_buf[i]);
	}
	return true;
}

bool test_EX9E(){
	reset_chip8();
	//TODO: implement
	return true;
}

bool test_EXA1(){
	reset_chip8();
	//TODO: implement
	return true;
}

bool test_FX07(){
	reset_chip8();
	delay_timer = 10;
	op_FX07(0x100);
	if (V[1] != 10){
		printf("Unexpected V[1], want: %i, got: %i\n", 10, V[1]);
		return false;
	}
	return true;
}

bool test_FX0A(){
	reset_chip8();
	//TODO: implement
	return true;
}

bool test_FX15(){
	reset_chip8();
	V[1] = 10;
	op_FX15(0x100);
	if (delay_timer != 10){
		printf("Unexpected delay_timer, want: %i, got: %i\n", 10, delay_timer);
		return false;
	}
	return true;
}

bool test_FX18(){
	reset_chip8();
	V[1] = 10;
	op_FX18(0x100);
	if (sound_timer != 10){
		printf("Unexpected sound_timer, want: %i, got: %i\n", 10, sound_timer);
		return false;
	}
	return true;
}

bool test_FX1E(){
	reset_chip8();
	V[1] = 0x50;
	I = 0x30;
	op_FX1E(0x100);
	if (I != 0x80){
		printf("Unexpected I value, want: 0x%X, got: 0x%X\n", 0x80, I);
		return false;
	}
	return true;
}

bool test_FX29(){
	//Covered in test_get_font_addr()
	return true;
}

bool test_FX33(){
	//TODO: implement
	return true;
}

bool test_FX55(){
	//TODO: implement
	return true;
}

bool test_FX65(){
	//TODO: implement
	return true;
}

int test_opcodes() {
  TEST(test_00E0);
  TEST(test_00EE);
  TEST(test_1NNN);
  TEST(test_2NNN);
  TEST(test_3XNN);
  TEST(test_4XNN);
  TEST(test_5XY0);
  TEST(test_6XNN);
  TEST(test_7XNN);
	TEST(test_8XY0);
	TEST(test_8XY1);
	TEST(test_8XY2);
	TEST(test_8XY3);
	TEST(test_8XY4);
	TEST(test_8XY5);
	TEST(test_8XY6);
	TEST(test_8XY7);
	TEST(test_8XYE);
	TEST(test_ANNN);
	TEST(test_BNNN);
	TEST(test_CXNN);
	TEST(test_DXYN);
	TEST(test_EX9E);
	TEST(test_EXA1);
	TEST(test_FX07);
	TEST(test_FX0A);
	TEST(test_FX15);
	TEST(test_FX18);
	TEST(test_FX1E);
	TEST(test_FX29);
	TEST(test_FX33);
	TEST(test_FX55);
	TEST(test_FX65);
  return 0;
}
