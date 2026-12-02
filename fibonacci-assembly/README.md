# Fibonacci em Assembly

Sequência de Fibonacci em Assembly x86-64 para Linux. O programa pede um N de 0 a 7 e imprime os termos separados por espaço, usando a syscall `write`.

## Executar

No Linux:

```bash
nasm -f elf64 -o fibonacci.o "codigo fibonacci assembly.txt"
ld -o fibonacci fibonacci.o
./fibonacci
```

Se o montador exigir a extensão `.asm`, renomeie o fonte antes do `nasm`. O relatório está em `relatorio tecnico fibonacci assembly.docx`.
