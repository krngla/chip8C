#pragma once
#include "chip8.h"
void op_noop(word code);
//0x0nnn
void op_0NNN(word code);
void op_00E0(word code);
void op_00EE(word code);
//0x1nnn
void op_1NNN(word code);
//0x2nnn
void op_2NNN(word code);
//0x3nnn
void op_3XNN(word code);
//0x4nnn
void op_4XNN(word code);
//0x5nnn
void op_5XY0(word code);
//0x6nnn
void op_6XNN(word code);
//0x7nnn
void op_7XNN(word code);
//0x8nnn
void op_8XY0(word code);
void op_8XY1(word code);
void op_8XY2(word code);
void op_8XY3(word code);
void op_8XY4(word code);
void op_8XY5(word code);
void op_8XY6(word code);
void op_8XY7(word code);
void op_8XYE(word code);
//0x9nnn
void op_9XY0(word code);
//0xAnnn
void op_ANNN(word code);
//0xBnnn
void op_BNNN(word code);
//0xCnnn
void op_CXNN(word code);
//0xDnnn
void op_DXYN(word code);
//0xEnnn
void op_EX9E(word code);
void op_EXA1(word code);
//0xFnnn
void op_FX07(word code);
void op_FX0A(word code);
void op_FX15(word code);
void op_FX18(word code);
void op_FX1E(word code);
void op_FX29(word code);
void op_FX33(word code);
void op_FX55(word code);
void op_FX65(word code);
