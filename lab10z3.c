#include <stdio.h>

typedef struct {
    float x;
    float y;
} Point;

int main(void)
{
    Point p;

    printf("Введите x: ");
    scanf("%f", &p.x);

    printf("Введите y: ");
    scanf("%f", &p.y);

    printf("Точка: (%.2f, %.2f)\n", p.x, p.y);

    return 0;
}