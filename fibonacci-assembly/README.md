# Fibonacci em Assembly

Sequência de Fibonacci em Assembly x86-64 para Linux. O programa pede um N de 0 a 7 e imprime os termos separados por espaço, usando a syscall `write`.

## Executar

No Linux:

```bash
nasm -f elf64 -o fibonacci.o fibonacci.asm
ld -o fibonacci fibonacci.o
./fibonacci
```

O relatório está em `relatorio tecnico fibonacci assembly.docx`.
