#pragma once
#include <stdint.h>

typedef uint8_t byte;
typedef uint16_t word;
typedef uint64_t line;

typedef struct sprite{
	byte height;
	byte buf[15];
}Sprite;

#define STACK_SIZE 0xF
extern byte memory[0x1000];
extern byte V[0x10];
extern word stack[STACK_SIZE];
extern byte SP;
extern word PC;
extern word I;

extern byte delay_timer;
extern byte sound_timer;

extern line frame_buf[32];

void reset_chip8();
void core_dump();
void push_stack(word address);
word pop_stack();
void clear_display();
void draw_sprite(byte x, byte y, Sprite sprite);
void load_fonts();
word get_font_addr(byte);
