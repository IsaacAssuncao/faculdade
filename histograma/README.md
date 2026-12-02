# Histograma

Comparação entre um histograma sequencial e um paralelo, em C, com pthreads. O programa conta 240.000 valores de 0 a 255, repete a medição 30 vezes e varia a quantidade de threads até 8.

Grupo: Antonio, Isaac, Igor e Leonardo.

## Executar

No Linux ou no Cloud Shell:

```bash
gcc -O2 -std=c11 -pthread grupo3_histograma.c -o histograma
./histograma
```

No Windows, com GCC instalado:

```powershell
gcc -O2 -std=c11 -pthread grupo3_histograma.c -o histograma.exe
.\histograma.exe
```

O relatório está em `Relatorio_Grupo3_Histograma.pdf`. A apresentação está em `Histograma_aed2-001.pptx`.
