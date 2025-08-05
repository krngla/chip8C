#pragma once
#define TEST(func) if(! func()){printf("Test for %s failed\n", #func);return -1;}


int test_chip8();
int test_opcodes();
