/**
 * keabord
 * 
 * Handles All things related to Keyboard
 * - Allows Keboard Subscription, for multiple handlers that require the keybord
 * - Allows Keyboard Dispatch, dispatches an inputted character to all its subscription
 * - Handles Scan Code reads and ascii conversion
 * 
 */

// Includes
#include "../keyboard.h"
#include "../types.h"
#include "../io.h"
#include "../input.h"

// UTILITIES

/**
 * readScanCode - reads a keyboard Scan Coe when an interrupt is raised
 */
u8int readScanCode(){
    return inb(KEYBOARD_DATA_PORT);
}

// MAIN

/**
 * Keyboard Handler - Handles Keyboard Interrupts
 */
void keyboardHandler(){
    u8int input;
    u8int ascii;

    // While the Keyboard controller (Intel 8042 has a scan code)
    while ((inb(KEYBOARD_COMMAND_PORT) & 1)) {

        // Read Scan Code
        input = readScanCode();

        // if its a break code (released key) or an unknown ascii, return
        if ((input & 0x80)) return;
        if (input > KEYBOARD_MAX_ASCII) return;

        // Convert to ascii
        ascii = scanCodeMap[input];
        if (ascii != 0) sendToBuffer(ascii);    
    }  
}
