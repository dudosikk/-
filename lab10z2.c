/* task2.c */
#include <stdio.h>

struct Student {
    char name[100];
    int age;
    float average;
};

int main(void) {
    struct Student students[3] = {
        { "Иван Петров",   19, 4.5f },
        { "Анна Смирнова", 20, 4.9f },
        { "Олег Кузнецов", 18, 3.8f }
    };

    printf("%-31s %-13s %-15s\n", "Имя", "Возраст", "Средний балл");

    for (int i = 0; i < 3; i++) {
        printf("%-38s %-6d %.2f\n", students[i].name, students[i].age,students[i].average);
    }

    return 0;
}
