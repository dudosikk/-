#include <stdio.h>

float find_median(int arr[], int size) {
     for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    if (size % 2 != 0) {
        return (float)arr[size / 2];
    } else {
        int mid1 = arr[(size / 2) - 1];
        int mid2 = arr[size / 2];
        return (float)(mid1 + mid2) / 2.0f;
    }
}

int main(void) {
    int n;

    printf("Введите количество элементов: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        return 1; 
    }

     int numbers[n]; 
    
    for (int i = 0; i < n; i++) {
        printf("Введите число %d: ", i + 1);
        scanf("%d", &numbers[i]);
    }

    float median = find_median(numbers, n);
    printf("Медиана: %.1f\n", median);

    return 0;
}
