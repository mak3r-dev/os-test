#ifndef INCLUDE_FILE_SYSTEM_H
#define INCLUDE_FILE_SYSTEM_H

#include "types.h"
// ========================================

#define MAX_HEADER_CHAR 16
#define MAX_SECTION_CHAR 16
#define MAX_SECTION_HEADERS 32
#define MAX_SECTIONS 32

// Data Structures
struct Header{
    // File Handler is the address of a function to simulate running a file
    u8int name[MAX_HEADER_CHAR];   
    u32int sectionIndex, fileHandler;

    // Stores the type in the lowest bit
    // 1 for directory and 0 for files
    u8int type_and_attr;
} __attribute__((packed));

struct Getter{
    u8int filledSection;
    int headerIdx;
} __attribute__((packed));

struct Section{ 
    struct Header headers[MAX_SECTION_HEADERS]; 
} __attribute__((packed));

struct FPT{
    struct Header entryHeader;
    struct Section FPTSections[MAX_SECTIONS];
} __attribute__((packed));


// Utilities

struct Header* getEntryHeader();
struct Section* getSection(int idx);
void loadName(u8int*, u8int*, int);
void recursedRemoval(u32int);
struct Getter getNewHeader(u32int);

// Main

void initFPT();
void createDirectory(u32int sectionIndex, u8int* dirName, int nameLen);
void createFile(u32int sectionIndex, void (*handler)(), u8int* fileName, int nameLen);
void removeDir(u32int sectionIndex, u32int headerIdx);
void removeFile(u32int sectionIndex, u32int headerIdx);
// ========================================
#endif // FILE_SYSTEM_H