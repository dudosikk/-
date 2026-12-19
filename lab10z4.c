#include <stdio.h>

#define PI 3.14159265358979f


enum ShapeType { CIRCLE, RECTANGLE };


struct Shape {
    enum ShapeType type;
    union {
        struct { float radius; } circle;
        struct { float width, height; } rectangle;
    } params;
};

float shape_area(const struct Shape *sh)
{
    if (sh->type == CIRCLE) {
        return PI * sh->params.circle.radius * sh->params.circle.radius;
    } else {
        return sh->params.rectangle.width * sh->params.rectangle.height;
    }
}

void print_shape(struct Shape sh)
{
    if (sh.type == CIRCLE) {
        printf("Круг (радиус = %.2f): площадь = %.2f\n",
               sh.params.circle.radius,
               shape_area(&sh));
    } else {
        printf("Прямоугольник (%.2f x %.2f): площадь = %.2f\n",
               sh.params.rectangle.width,
               sh.params.rectangle.height,
               shape_area(&sh));
    }
}




int main(void)
{
     //Создаём и выводим круг ПРИМЕР
    struct Shape c;
    c.type = CIRCLE;
    c.params.circle.radius = 5.0f;

    //Создаём и выводим прямоугольник ПРИМЕР
    struct Shape r;
    r.type = RECTANGLE;
    r.params.rectangle.width  = 4.0f;
    r.params.rectangle.height = 6.0f;

    print_shape(c);
    print_shape(r);

    return 0;
}
