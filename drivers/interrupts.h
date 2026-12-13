#ifndef INCLUDE_INTERRUPTS
#define INCLUDE_INTERRUPTS

#include "types.h"
// ========================================

// Configs
#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33

/* I/O port */
#define PIC_1_CPORT 0x20
#define PIC_2_CPORT 0xA0
#define PIC_1_DPORT 0x21
#define PIC_2_DPORT 0xA1

/* ICW INIT (ICW1 - ICW4) */

/* Sets to expect ICW4, so it knows its cascaded, starts init for slave*/
#define PIC_1_ICW1 0x11 /* Use with command port, 0x20, 0x11*/
#define PIC_2_ICW1 0x11 /* Use with command port, 0xA0, 0x11*/

/* Sets the starting vector to 32, Sets the slave to start at 40*/
#define PIC_1_ICW2 0x20 /* Use with data port, 0x21, 0x20*/
#define PIC_2_ICW2 0x28 /* Use with data port, 0xA1, 0x28*/
#define PIC_2_END PIC_2_ICW2 + 7 /* Defines the end of PIC 2's vectors*/

/* Tells the  Master PIC the slave PIC is connected to IRQ 2, tells the slave its identity is IRQ 2*/
#define PIC_1_ICW3 0x04 /* Use with data port, 0x21, 0x02*/ 
#define PIC_2_ICW3 0x02 /* Use with data port, 0xA1, 0x02*/

/* Initialized the master pic in 8086/88 mode (MCS-80/85) mode*/
#define PIC_1_ICW4 0x01 /* Use with command port, 0x20, 0x01*/
#define PIC_2_ICW4 0x01 /* Use with command port, 0xA0, 0x01*/

/* OCW */
#define PIC_ACKNOLEDGE 0x20 /* Use with command port, 0x20 or 0xA0, 0x20*/

// Data Structures
struct IDT{
    u16int size;
    u32int address;
} __attribute__((packed));

struct IDTDescriptor {
    /* The lowest 32 bits */
    u16int offset_low; // offset bits 0..15
    u16int segment_selector; // a code segment selector in GDT or LDT

    /* The highest 32 bits */
    u8int reserved; // Just 0.
    u8int type_and_attr; // type and attributes
    u16int offset_high; // offset bits 16..31
} __attribute__((packed));

struct cpu_state {
    u32int eax;
    u32int ebx;
    u32int ecx;
    u32int edx;
    u32int ebp;
    u32int esi;
    u32int edi;
} __attribute__((packed));

struct stack_state {
    u32int error_code;
    u32int eip;
    u32int cs;
    u32int eflags;
} __attribute__((packed));

// Utilities & ASM wrappers

void enable_interrupts();
void disable_interrupts();
void load_idt(u32int idt_address);
void picRemap();
void picAcknowledge(u32int);

void interruptHandler33(); // Defined in Interrupts.asm

// Main

void initIDT();
void interrupt_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack);
void initializeDescriptor(s32int, u32int);

// ========================================
#endif /* INCLUDE_INTERRUPTS */
