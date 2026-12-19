#include <stdio.h>

enum Season { WINTER, SPRING, SUMMER, AUTUMN };

int main(void)
{
    int num;

    printf("Введите номер сезона(0-Winter, 1-Spring, 2-Summer, 3-Autumn): ");
    if (scanf("%d", &num) != 1) {
        printf("Ошибка ввода\n");
        return 1;
    }

    enum Season s = (enum Season)num;

    if (s == WINTER) {
        printf("Winter\n");
    } else if (s == SPRING) {
        printf("Spring\n");
    } else if (s == SUMMER) {
        printf("Summer\n");
    } else if (s == AUTUMN) {
        printf("Autumn\n");
    } else {
        printf("Неизвестный сезон\n");
    }

    return 0;
}