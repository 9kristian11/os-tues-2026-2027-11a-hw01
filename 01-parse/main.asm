default rel

section .data
    number db "0099", 0
    buffer times 20 db 0

section .text
    global _start

parse:
    xor rbx, rbx

.parse_loop:
    movzx rax, byte [rsi]
    test al, al
    je .parse_done

    sub al, '0'
    imul rbx, rbx, 10
    add rbx, rax

    inc rsi
    jmp .parse_loop

.parse_done:
    ret

print:
    mov rax, rbx            ; chislo za pechat
    lea r8, [buffer + 19]   ; krai na bufera
    xor rcx, rcx
    mov r9, 10

.print_loop:
    xor rdx, rdx
    div r9                  ; rax = chastno, rdx = ostatyk
    add dl, '0'
    dec r8
    mov [r8], dl
    inc rcx

    test rax, rax
    jnz .print_loop

    mov rax, 1              ; sys_write
    mov rdi, 1              ; stdout
    mov rsi, r8
    mov rdx, rcx
    syscall
    ret

_start:
    mov rsi, number
    call parse

    inc rbx                 ; +1
    call print

    mov rax, 60             ; sys_exit
    xor rdi, rdi
    syscall