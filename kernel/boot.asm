; OpenBerlyx Kernel Boot Assembly
; 64-bit entry point and early initialization

section .text
bits 64

global _start
extern kernel_main

_start:
    ; Clear direction flag
    cld
    
    ; Set up stack
    mov rsp, stack_top
    
    ; Clear BSS section
    mov rdi, bss_start
    mov rcx, bss_end
    sub rcx, rdi
    xor rax, rax
    rep stosb
    
    ; Call kernel main
    call kernel_main
    
    ; Halt if kernel_main returns
    cli
halt_loop:
    hlt
    jmp halt_loop

section .bss
align 16
stack_bottom:
    resb 16384  ; 16KB stack
stack_top:

; BSS section markers
extern bss_start
extern bss_end
