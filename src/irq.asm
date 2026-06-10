section .text
extern irq_handler

%macro IRQ 1
global irq%1
irq%1:
    push dword 0
    push dword %1
    call irq_handler
    add esp, 8
    iret
%endmacro

IRQ 32
IRQ 33
IRQ 34
IRQ 35
IRQ 36
IRQ 37
IRQ 38
IRQ 39
IRQ 40
IRQ 41
IRQ 42
IRQ 43
IRQ 44
IRQ 45
IRQ 46
IRQ 47
