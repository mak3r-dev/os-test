extern kMain                                       ; C Kernel Entry Point
extern stackTest                                   ; Performs a Stack
extern shutdownKernel                              ; shutsdown kernel.

KERNEL_STACK_SIZE equ 4096      ; size of stack in bytes


section .bss
align 4                                 ; align at 4 bytes
kernel_stack:                           ; label points to beginning of memory
    resb KERNEL_STACK_SIZE   


global loader                                      ; the entry symbol for ELF
MAGIC_NUMBER equ 0x1BADB002                        ; define the magic number constant
FLAGS        equ 0x0                               ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER                     ; calculate the checksum
                                                   ; (magic number + checksum + flags should equal 0)


section .text                                      ; start of the text (code) section
align 4                                            ; the code must be 4 byte aligned
    dd MAGIC_NUMBER                                ; write the magic number to the machine code,
    dd FLAGS                                       ; the flags,
    dd CHECKSUM                                    ; and the checksum


push_magic_number_into_eax:                        ; Worksheet2, Part1 TASK 1
    mov eax, 0xCAFEBABE                            ; place the number 0xCAFEBABE in the register eax
    ret

loader:                                            ; the loader label (defined as entry point in linker script)

    ; Load Magic number into eax   
    call push_magic_number_into_eax

    ; SetUp Stack.
    mov esp, kernel_stack + KERNEL_STACK_SIZE  
    push 9                                         ; v2 - the third value for the satckTest
    push 3                                         ; v1 - the second value for the satckTest
    push 9                                         ; v  - the first value for the satckTest
    call stackTest;

    ; Entry Point to C
    call kMain;

    ; Stack CleanUp
    add esp, 12                                     ; 12 bytes for the current configuration

global shutdown_asm
shutdown_asm:
    call shutdownKernel
    ret