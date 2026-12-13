#ifndef INCLUDE_INPUT_H
#define INCLUDE_INPUT_H

#include "types.h"
// ========================================
#define MAX_BUFFER_SIZE 256
#define INPUT_MAX_WAITLIST 256

// UTILITIES

void updatePointers(u8int pointerType);
u8int isBufferFull();
u8int isBufferEmpty();
void ISubscribe(void (*handler)(char));

// MAIN

void sendToBuffer(char character);
u8int getc();
u8int* readLine(u8int terminator);
// ========================================
#endif // INCLUDE_INPUT_H