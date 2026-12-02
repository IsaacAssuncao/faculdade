#include <stdio.h>

int main()
{
    char nome[10] = "Isaac";
    char *p = nome;
    while(*p != '\0')
    {
        printf("%c", *p);
        p++;
    }

    return 0;
}