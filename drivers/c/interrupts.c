/**
 * Interrupts
 * 
 * Handles All things related to interrupt, including IDT, PIC and Interrupt Handlers
 * 
 */

// Includes
#include "../interrupts.h"
#include "../io.h"
#include "../keyboard.h"
#include "../framebuffer.h"

// Configs
struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

// Utilities

/**
 * picRemap - Remaps the PIC vectors so it starts from 32, rather than 0
 */
void picRemap(){
    // PIC 1 Init
    outb(PIC_1_CPORT,PIC_1_ICW1);
    outb(PIC_1_DPORT,PIC_1_ICW2);
    outb(PIC_1_DPORT,PIC_1_ICW3);
    outb(PIC_1_DPORT,PIC_1_ICW4);

    // PIC 2 Init
    outb(PIC_2_CPORT,PIC_2_ICW1);
    outb(PIC_2_DPORT,PIC_2_ICW2);
    outb(PIC_2_DPORT,PIC_2_ICW3);
    outb(PIC_2_DPORT,PIC_2_ICW4);  
}

/**
 * Acknowledges a interrupt request
 * 
 * @param interrupt the interrupt's vector (the PIC vector)
 */
void picAcknowledge(u32int interrupt){
    if (interrupt < PIC_1_ICW2 || interrupt > PIC_2_END) return;

    if (interrupt >= PIC_2_ICW2) {           
        outb(PIC_2_CPORT, PIC_ACKNOLEDGE);
    }
    outb(PIC_1_CPORT, PIC_ACKNOLEDGE);
}

/**
 * initializeDescriptor - This function loads the Interrupt Handler 
 * Information into its correct vector in the IDT 
 * 
 * @param index The index for this Handler
 * @param address The main function Address
 */
void initializeDescriptor(s32int index, u32int address){

    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF; // offset bits 0..15
    idt_descriptors[index].offset_low = (address & 0xFFFF); // offset bits 16..31

    idt_descriptors[index].segment_selector = 0x08; // The second (code) segment selector in GDT: one segment is 64b.
    idt_descriptors[index].reserved = 0x00; // Reserved.

    // P (If present memory) | DPL (Privledge levels) || Interrupt Gate (0x1110 - 0xE)
    idt_descriptors[index].type_and_attr = (0x01 << 7) | (0x00 << 6) | (0x00 << 5) | 0xe; 
}

// MAIN

/**
 * initIDT - Loads a specified handler into the IDT, calls another function with adds the full info.
 * 
 * - Prepares the IDT loading format (16bit for the size of the IDT and 32bit for the address of the Table in memory)
 * - Remaps PIC vectors, to 32 onwards
 * - Unmasks the Keyboard IRQ for keyboard interrupts
 * - Enables Interrupts
 */
void initIDT(){

    // Load Handlers Into the IDT
    initializeDescriptor(INTERRUPTS_KEYBOARD, (u32int) interruptHandler33);

    // Prepare the IDT loading format (16bit intg)
    idt.address = (s32int) &idt_descriptors;
    idt.size = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT;

    // Loads the IDT & Remaps PIC
    load_idt((s32int) &idt);
    picRemap();

    // Unmask keyboard interrupt (IRQ1)
    outb(0x21, ~(1 << 1));
    enable_interrupts();
}

/* Interrupt handlers
********************************************************/

/**
 * interruptHandler - Gracefully routes an interrupt vector to its dedicted handler and acknowledges interupts
 * 
 * @param cpu An unused parameter, this is to adhre with cdecl parameter passing. 
 * as the cpu registers are pushed into the stack after the interrupt Number is pushed, 
 * a parameter is needed to unpack those register data, whilst still allowing the 
 * interruptNumber to be loaded correctly
 * 
 * @param interrupt the Interrupt vector
 * @param stack Similar to teh unsed cpu param, gracefully allows the pushed cpu codes for 
 * returning and error handling, without messing up cdecl parameter passing standards
 */
void interruptHandler(__attribute__((unused)) struct cpu_state cpu, u32int interrupt, __attribute__((unused)) struct stack_state stack) {

    switch (interrupt) {
        case INTERRUPTS_KEYBOARD: 
            keyboardHandler();
            picAcknowledge(interrupt);
            break;

        default: break;
    }  
}

