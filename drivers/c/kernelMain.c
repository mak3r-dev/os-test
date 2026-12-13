/**
 * Main Kernel
 * 
 * This is teh Main Kernel Orchestra, every single function will be executed, or
 * routed from here
 * 
 * - Handles Stack Test
 * - Handles Interrupt Initialization
 * - Handles File Partitioning
 * - Handles Terminal Related Actions
 */


// Include
#include "../types.h"
#include "../kernelMain.h"
#include "../interrupts.h"
#include "../filesystem.h"
#include "../framebuffer.h"
#include "../terminal.h"

// Config
u8int terminalHold = 1;
u32int stack_test_value;

// Utilities
int sum_of_three(int v, int v1, int v2){ return v + v1 + v2;}
int mult_of_three(int v, int v1, int v2){ return v * v1 * v2;}
int div_of_three(int v, int v1, int v2){ return v / v1 / v2;}

/**
 * stackTest - Performs a stack test, if specified
 */
void stackTest(int v, int v1, int v2){ 
    stack_test_value = sum_of_three(v,v1,v2);
}

/**
 * shutdownKernel - Shuts down the OS
 */
void shutdownKernel(){
    terminalHold = 0;
}

/**
 * @brief kMain - The Entry Function to the Kernal, takes in a list of inteegr arguments
 */
void kMain(){
    /* Main Kernel Initialization
    ********************************************************/

    initFPT();
    initIDT();
    initFramebuffer(WHITE,BLACK);
    initTerminal();

    /*********************************************************/
    // Termination Hold
    while (terminalHold){}
}

int main(){
    return 0;
}