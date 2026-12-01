default rel

section .data
    number db "0099", 0
    buffer times 20 db 0

section .text
    global _start

parse:
    ; Допълнете тук
    ret

print:
    ; Поставете функцията print от задачата в час
    ret

_start:
    mov rsi, number
    call parse

    ; Добавете 1 към полученото число

    call print

    mov rax, 60
    mov rdi, 0
    syscall
