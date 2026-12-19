#include <stdio.h>


int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0; 
        }
    }

    return 1;
}

int main() {
    int number;

    printf("Введите целое число: ");
    if (scanf("%d", &number) != 1) {
        printf("Ошибка: введено нецелое число или текст.\n");
        return 1;
    }

    if (is_prime(number)) {
        printf("Число %d является простым.\n", number);
    } else {
        printf("Число %d не является простым.\n", number);
    }

    return 0;
}
