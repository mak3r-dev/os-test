/**
 * Framebuffer
 * 
 * Handles all functions related to the TPI.
 * - Allows Character Writes
 * - Allows Character Deletion
 * - Allows Display Colur Configuration
 * - Allows Open function to configure visuals
 * - Allows Cursor Updates
 * 
 * @note Subscribes to the keyboard event, to recieve characters
 */


// Includes
#include "../framebuffer.h"
#include "../types.h"
#include "../io.h"

// Configuration
struct Cursor cursor;
struct Visual configVisual;

char* startingAddr = (char*) 0x000B8000;
u8int display[ROW * COLUMN];

int shiftIdx = 0;
// UTILITIES

/**
 * getFg - returns the current Foreground
 */
u8int getFg(){return configVisual.fg;}

/**
 * getBg - returns the current background
 */
u8int getBg(){return configVisual.bg;}

/**
 * setFg - sets teh forground of teh frambuffer
 * 
 * @param newColr The new colur for the foregreound
 */
void setFg(u8int newColr){configVisual.fg = newColr;}

/**
 * setBg - sets thr background of teh frambuffer
 * 
 * @param newColr The new colur for the background
 */
void setBg(u8int newColr){ configVisual.bg = newColr;}

// MAIN

/**
 * initFramebuffer - Configures the foreground, the background and then clears teh screen.
 * 
 * @param fg The foregreound
 * @param bg The background
 */
void initFramebuffer(u8int fg, u8int bg){
    setFg(fg);
    setBg(bg);

    clearScreen();
}

/**
 * moveCuror - Moves the visual cursor to an address. 
 * 
 * @param addr The address to move the cursor
 */
void moveCursor(u32int addr){

    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,   ((addr >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    addr & 0x00FF);
}

/**
 * increment - Increment the Cursor position on the frambuffer
 * 
 * - uses twice the update value, to account for 16bit pixel data.
 * - the display is configure for 8bit pixel data, so each 2 index is for 1 pixel.
 * - move the cursor to teh next position, the cursor is takes 1 pixel (so division by 2)
 * 
 */
void increment(){
    
    // End of the column = newLine
    if (cursor.column == COLUMN * 2){
        newLine();
    
    // Normal line, move cursor forward
    } else { cursor.column += 2; }
    
    // Last Row, about to go out of bounds, returns to the first row
    if (cursor.row == ROW * 2) cursor.row = 0;   
    
    // move cursor
    u32int addr = getAddr();
    moveCursor(addr / 2);  
}

/**
 * decrement - Dncrement the Cursor position on the frambuffer
 * 
 * - uses twice the update value, to account for 16bit pixel data.
 * - the display is configure for 8bit pixel data, so each 2 index is for 1 pixel.
 * 
 */
void decrement(){

    // Normal Line
    if (cursor.column > 0){
        cursor.column -= 2;

    // End of the line
    }else if (cursor.column == 0 && cursor.row > 0){    
        cursor.column = COLUMN * 2;
        cursor.row -= 2;
    }

    // move cursor
    u32int addr = getAddr();
    moveCursor(addr / 2);  
}

/**
 * getAddr - Using the cursor column and row, gets the corresponding address on the framebuffer.
 * 
 * for all normal cases except for the first row, the address is cursor.row * COLUMN + cursor.column
 * cursor.row * COLUMN, gets the current row. +cursor.column, gets the appropriate offset
 * 
 * for teh first row, the formula above is added by 2. this becaue 80*1 = 80, 
 * if we want the first row we need 82, rather we get 80, to offset add by 2
 */
int getAddr(){
    if (cursor.row == 1) return cursor.row * COLUMN + cursor.column + 2;
    return cursor.row * COLUMN + cursor.column;
}

/**
 * newLine - creates a new line. this is done by resetting column to 0 and incrementing row
 */
void newLine(){
    cursor.column = 0;
    cursor.row += 2;
}

/**
 * clearScreen - This clears the frambuffer screen. each value in the pixel is set to 0, 
 * thier visual data is set to teh configuration visuals, offsetted by 2 to acount for 16bit pixel data
 */
void clearScreen(){
    // Get the default visual for the screen
    u8int visual = (configVisual.bg << 4) | (configVisual.fg & 0xF);

    // Rewrite pixel visuals with no character
    int idx = 0;
    for (int i=0; i < ROW * COLUMN; i++){      
        startingAddr[idx] = 0;  
        startingAddr[idx + 1] = visual;
        idx += 2;
    }

    // reset coursor and indices completely.
    cursor.column = 0;
    cursor.row = 0;
    moveCursor(0);   
}

/**
 * writeChar - A function which writes a char to the cursor position
 * 
 * @param character The character to write to teh cursor position
 */
void writeChar(char character){
    u32int addr = getAddr();
    startingAddr[addr] = character;
    startingAddr[addr + 1] = (configVisual.bg << 4) | (configVisual.fg & 0x0F);

    // Move Cursor
    increment(0); 
}

/**
 * printString - prints a string to teh terminal
 * 
 * @param string The string to print as an array
 * @param len The length of the string
 */
void printString(u8int* string, int len){

    for (int i = 0; i < len; i++) writeChar(string[i]);   
}

/**
 * delChar - Deletes a character at teh current cursor position.
 * 
 * - For Normal Line, (if cursor.column > 0), decrement the column and decrement cursor
 * - For FEOL (Final End of line), (if the cursor.column = 0 && cursor.row < 0), just delete the character
 * - For EOL (End of Line), (if the coursor.column = 0 && cursor.row > 0), decrement row and 
 * set to the last column (in the prev line)
 */
void delChar(){
    decrement(0);

    // Set Char to Zero
    int addr = getAddr();
    startingAddr[addr] = 0;
    startingAddr[addr + 1] = (configVisual.bg << 4) | (configVisual.fg & 0x0F);   
}