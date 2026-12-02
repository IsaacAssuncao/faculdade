section .data
    msg db "Digite N (0-7): "
    msg_len equ $ - msg

    space db ' '
    newline db 10

section .bss
    input resb 2

section .text
    global _start

_start:

    ; Exibe mensagem
    mov rax, 1
    mov rdi, 1
    mov rsi, msg
    mov rdx, msg_len
    syscall

    ; Lê entrada
    mov rax, 0
    mov rdi, 0
    mov rsi, input
    mov rdx, 2
    syscall

    ; ASCII -> inteiro
    movzx r9, byte [input]
    sub r9, '0'

    ; Chama fibonacci
    call fibonacci

    ; Finaliza programa
    mov rax, 60
    xor rdi, rdi
    syscall


fibonacci:

    ; Salva registradores
    push rbx
    push r12
    push r13
    push r8
    push r10

    ; a = 0
    mov r12, 0

    ; b = 1
    mov r13, 1

    ; contador = 0
    mov r8, 0

loop_fib:

    ; contador < N ?
    cmp r8, r9
    jge fim

    ; Converte para ASCII
    mov al, r12b
    add al, '0'
    mov [input], al

    ; write(numero)
    mov rax, 1
    mov rdi, 1
    mov rsi, input
    mov rdx, 1
    syscall

    ; write(espaço)
    mov rax, 1
    mov rdi, 1
    mov rsi, space
    mov rdx, 1
    syscall

    ; temp = a + b
    mov r10, r12
    add r10, r13

    ; a = b
    mov r12, r13

    ; b = temp
    mov r13, r10

    ; contador++
    inc r8

    jmp loop_fib

fim:

    ; quebra linha
    mov rax, 1
    mov rdi, 1
    mov rsi, newline
    mov rdx, 1
    syscall

    ; Restaura registradores
    pop r10
    pop r8
    pop r13
    pop r12
    pop rbx

    ret