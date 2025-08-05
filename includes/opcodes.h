#pragma once
#include "chip8.h"
void op_noop(word);
//0x0nnn
void op_00E0(word);
void op_00EE(word);
//0x1nnn
void op_1NNN(word);
//0x2nnn
void op_2NNN(word);
//0x3nnn
void op_3XNN(word);
//0x4nnn
void op_4XNN(word);
//0x5nnn
void op_5XY0(word);
//0x6nnn
void op_6XNN(word);
//0x7nnn
void op_7XNN(word);
//0x8nnn
void op_8XY0(word);
void op_8XY1(word);
void op_8XY2(word);
void op_8XY3(word);
void op_8XY4(word);
void op_8XY5(word);
void op_8XY6(word);
void op_8XY7(word);
void op_8XYE(word);
//0x9nnn
void op_9XY0(word);
//0xAnnn
void op_ANNN(word);
//0xBnnn
void op_BNNN(word);
//0xCnnn
void op_CXNN(word);
//0xDnnn
void op_DXYN(word);
//0xEnnn
void op_EX9E(word);
void op_EXA1(word);
//0xFnnn
void op_FX07(word);
void op_FX0A(word);
void op_FX15(word);
void op_FX18(word);
void op_FX1E(word);
void op_FX29(word);
void op_FX33(word);
void op_FX55(word);
void op_FX65(word);
