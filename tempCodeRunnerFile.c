#include <stdio.h>

typedef struct {
    float x;
    float y;
} Point;

int main(void)
{
    Point p;

    printf("Enter x: ");
    scanf("%f", &p.x);

    printf("Enter y: ");
    scanf("%f", &p.y);

    printf("Point: (%.2f, %.2f)\n", p.x, p.y);

    return 0;
}