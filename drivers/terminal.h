#ifndef INCLUDE_TERMINAL_H
#define INCLUDE_TERMINAL_H

#include "types.h"
#include "filesystem.h"
// ========================================

#define DATA_LEN 256
#define MAX_DIR_ENTRY 32
#define COMMAND_COUNT 10
#define MAX_COMMAND_LEN 9

// Data Structures
struct Path{
    u32int FPTSection;
    struct Header* FPTHeader; 
} __attribute__((packed));

struct Command{
    u8int data[DATA_LEN], command[DATA_LEN / 8];
} __attribute__((packed));

struct Terminal{

    // File Partitioning
    u32int pathIdx, dirPathStrIdx;
    u8int dirPathStr[MAX_DIR_ENTRY * 8];
    struct Path path[MAX_DIR_ENTRY];

    // Command Handling
    u8int OP;
    u32int cmdIdx, dataIdx, tabCmdIdx;
    u8int data[DATA_LEN], command[DATA_LEN / 8];

    int tabCommands[DATA_LEN / 8];
} __attribute__((packed));

// Utilities
u8int strCmp(u8int* str1, u8int* str2, int len);
int getStrLen(u8int* str);

// Main

void initTerminal();
void startLoop();
void updateDirPathStr(u8int* pathName, int nameLen, u8int action, u8int addBackSlash);
void printDir();
void handleDelete();
void handleEnter();
void handleSpace();
void handleCharacter(char character);
void routeTerminalChar(char character);
void resetCommandEntry();
void printCommandError();
void runCommand();

// Terminal commands

void echo();
void help();
void clear();
void shutdown();
void mkdir();
void mkfile();
void cd();
void ls();
void version();
void rm();

void __attribute__((cdecl))shutdown_asm();
// ========================================
#endif // TERMINAL_H