#include <stdio.h>

void quicksort(int arr[], int left, int right) {
    int i = left;
    int j = right;
    int pivot = arr[(left + right) / 2]; 

    while (i <= j) {
        while (arr[i] < pivot) i++; 
        while (arr[j] > pivot) j--; 
        if (i <= j) {
            int temp = arr[i]; 
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j)  quicksort(arr, left, j);
    if (i < right) quicksort(arr, i, right);
}

int main() {
    int a[] = {9, 2, 7, 1, 5, 3, 8}; //пример масиива
    int n = sizeof(a) / sizeof(a[0]);
    printf("Исходный массив: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");

    quicksort(a, 0, n - 1);

    printf("Отсортированный массив: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }

    return 0;
}
