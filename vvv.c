#include <stdio.h>

int main(void) {
    char s[100];
    char from, to;

    printf("Введите строку: ");
    scanf("%99s", s);

    printf("Введите символ, КОТОРЫЙ нужно заменить: ");
    scanf(" %c", &from);
    printf("Введите символ, НА который нужно заменить: ");
    scanf(" %c", &to);

    char *p = s; 
    int replacements = 0;

    while (*p != '\0') {
        if (*p == from) {
            *p = to;
            replacements++;
        }
        p++;
    }

    printf("Преобразованная строка: %s\n", s);
    printf("Количество сделанных замен: %d\n", replacements);

    return 0;
}
