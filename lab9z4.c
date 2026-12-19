#include <stdio.h>

int quickselect(int arr[], int left, int right, int k) {
    if (left == right) {
        return arr[left];
    }

    int pivot = arr[(left + right) / 2];
    int i = left;
    int j = right;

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

    if (k <= j) {
        return quickselect(arr, left, j, k);
    }
    if (k >= i) {
        return quickselect(arr, i, right, k);
    }

    return arr[k];
}

double find_median(int x[], int n) {
    if (n % 2 == 1) {
        return quickselect(x, 0, n - 1, n / 2);
    } else {
        int a = quickselect(x, 0, n - 1, n / 2 - 1);
        int b = quickselect(x, 0, n - 1, n / 2);
        return (a + b) / 2.0;
    }
}

int main() {
    int x[] = {9, 2, 7, 1, 5, 3, 8};
    int n = sizeof(x) / sizeof(x[0]);

    printf("Исходный массив: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", x[i]);
    }
    printf("\nМедиана: %.1f", find_median(x, n));

    return 0;
}
