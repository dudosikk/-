#include <stdio.h>

int count(int arr[], int i) {
    if (arr[i] == 0) {
        return 0;
    }
    return 1 + count(arr, i + 1);
}

int main() {
    int a[] = {5, 12, 8, 3, 0}; // 0 в данному случае не элемент массива, а "конец", не считая его элементом
    printf("Массив: ");
    for (int i = 0; a[i] != 0; i++) {
        printf("%d ", a[i]);
    }
    printf("\nКоличество элементов в массиве: %d", count(a, 0));
    return 0;
}
