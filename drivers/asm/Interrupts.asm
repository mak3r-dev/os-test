extern interruptHandler

global load_idt, enable_interrupts, disable_interrupts

load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret

enable_interrupts:
    sti
    ret


disable_interrupts:
    cli
    ret


%macro no_error_code_interrupt_handler 1
    global interruptHandler%1
    interruptHandler%1:
        push dword 0 ; push 0 as error code
        push dword %1 ; push the interrupt number
        jmp common_interrupt_handler ; jump to the common handler
%endmacro

%macro error_code_interrupt_handler 1
    global interruptHandler%1
    interruptHandler%1:
        push dword %1 ; push the interrupt number
        jmp common_interrupt_handler ; jump to the common handler
%endmacro

common_interrupt_handler: ; the common parts of the generic interrupt handler

    ; save the registers
    push eax
    push ebx
    push ecx
    push edx
    push ebp
    push esi
    push edi

    ; call the C function
    call interruptHandler

    ; restore the registers
    pop edi
    pop esi
    pop ebp
    pop edx
    pop ecx
    pop ebx
    pop eax

    ; restore the esp
    add esp, 8

    ; return to the code that got interrupted
    iret

no_error_code_interrupt_handler 33 ; create handler for interrupt 1 (keyboard)
