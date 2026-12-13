global outb,inb

; =============================================== ;
; OUTB : Sends data to the cursor I/O Port 
; stack: [esp + 8] the data byte
;        [esp + 4] the I/O port
;        [esp    ] return address

outb:
    mov al, [esp + 8]                    ; move the data to be sent into the al register
    mov dx, [esp + 4]                    ; move the address of the I/O port into the dx register
    out dx, al                           ; send the data to the I/O port
    ret                                  ; return to the calling function
; =============================================== ;

; =============================================== ;
; INB : Takes in the address of the port and gest the data
; stack: [esp + 4] the address byte
;        [esp    ] return address
inb:
    mov dx, [esp + 4]                    ; move the address of the I/O port into the dx register    
    in al, dx                            ; load teh data from dx into eax's 8 bit low
    ret                                  ; return to teh caller
; =============================================== ;