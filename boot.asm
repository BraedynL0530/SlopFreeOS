BITS 32


SECTION .text
    align   4
    dd      0x1BADB002          ;number value  to indentify the header
    dd      0x00                ; Flags
    dd      - (0x1BADB002+0x00) ; Checksum value should be 0 when magic number is added to the flags

GLOBAL start
EXTERN kernel_main

start:
    cli                 ; Clear interrupts
    call kernel_main    ; We are calling kernel_main() from the kernel.c file
    jmp end             ; We jump to the end after the function has been called

end:
    hlt                 ; Halt execution
    jmp end             ; Jump back to end label