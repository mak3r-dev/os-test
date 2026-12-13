/**
 * Input
 * 
 * A dedicated system to process systm inputs
 */

// Config
#include "../types.h"
#include "../input.h"
#include "../framebuffer.h"
#include "../keyboard.h"

// Config
u32int front = 0; 
u32int back = 0;
u8int buffer[MAX_BUFFER_SIZE];

int waitCount = 0;
void (*wating[INPUT_MAX_WAITLIST])(char);

// UTILITIES

/**
 * updatePointers - Updates the pointers based on the type
 * 
 * @param pointerType if 1, update front, else the back pointer
 */
void updatePointers(u8int pointerType){
    if (pointerType == 0 && back != MAX_BUFFER_SIZE){
        back++;
    }else if(back == MAX_BUFFER_SIZE) {
        back = 0;
    };

    if (pointerType == 1 && front != MAX_BUFFER_SIZE){
        front++;
    }else if(front == MAX_BUFFER_SIZE) {
        front = 0;
    };
}

/**
 * isBufferFull - Checks if a buffer is full
 * 
 * A Buffer is full when the front and back pointers are the same 
 */
u8int isBufferFull(){
    return (front == back) & (buffer[front] != '\0' && buffer[back] != '\0');
}

/**
 * isBufferEmpty - Checks if a buffer is empty
 * A buffer is empty if the front and back pointer are the same 
 * and the character at their position is a null terminator.
 */
u8int isBufferEmpty(){
    return (front == back) & (buffer[front] == '\0' && buffer[back] == '\0');
}

/**
 * ISubscribe - A function that allows the user to add in any function that 
 * will receive keyboard inputs when a character is recived
 * 
 * @param function The function to add to teh event table.
 */
void ISubscribe(void (*handler)(char)){
    // if the events table is full
    if (waitCount >= INPUT_MAX_WAITLIST) return;

    wating[waitCount] = handler;
    waitCount++;
}

// MAIN

/**
 * sendToBuffer - Revieves a character from the keyboard interrupts and
 * stores it inside the input buffer.
 * 
 * @param character The character to input into the buffer.
 */
void sendToBuffer(char character){
    if (isBufferFull()) return;
    
    buffer[back] = (u8int) character;
    updatePointers(0);

    // Send to subscribers 
    if (waitCount > 0){
        wating[waitCount - 1](getc());
        waitCount--;
    } 
}

/**
 * getc - returns a character from the buffer
 */
u8int getc(){
    if (isBufferEmpty()) return '\0';
    
    u8int ch = buffer[front];
    buffer[front] = '\0';
    
    updatePointers(1);
    return ch;
}

/**
 * readLine - reads anline until the terminator
 * 
 * @param terminator The terminator
 */
u8int* readLine(u8int terminator){
    if (isBufferEmpty()) return '\0';

    u8int* input_buffer = 0;
    u8int ch = 0; int i = 0;
    while (ch != terminator){
        ch = buffer[i];
        input_buffer[i] = ch;

        i++;
    }

    return input_buffer;
    
}