#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H

#include "types.h"
// ========================================

#define ROW 25
#define COLUMN 80

// Colours
#define BLACK         0x0
#define BLUE          0x1
#define GREEN         0x2
#define CYAN          0x3
#define RED           0x4
#define MAGENTA       0x5
#define BROWN         0x6
#define LIGHT_GREY    0x7
#define DARK_GREY     0x8
#define LIGHT_BLUE    0x9
#define LIGHT_GREEN   0xA
#define LIGHT_CYAN    0xB
#define LIGHT_RED     0xC
#define LIGHT_MAGENTA 0xD
#define YELLOW        0xE
#define WHITE         0xF

// The I/O ports
#define FB_COMMAND_PORT         0x3D4
#define FB_DATA_PORT            0x3D5

// The I/O port commands
#define FB_HIGH_BYTE_COMMAND    14
#define FB_LOW_BYTE_COMMAND     15

// Data Structures
struct Cursor{
    u16int column, row;
} __attribute__((packed));

struct Visual{
    u8int bg, fg;
} __attribute__((packed));

// UTILITIES

u8int getFg();
u8int getBg();
void setFg(u8int Colr);
void setBg(u8int Colr);

// MAIN

void initFramebuffer(u8int fg, u8int bg);
void updatePos();
int getAddr();
void newLine();
void clearScreen();
void writeChar(char);
void printString(u8int* string, int len);
void delChar();
void moveCursor(u32int);

// ========================================
#endif /* INCLUDE_IO_H */