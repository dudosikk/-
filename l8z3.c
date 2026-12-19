#include <stdio.h>

void reverse_array(int arr[], int size) {
    int start = 0;
    int end = size - 1;

    while (start < end) {
        int temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;
        start++;
        end--;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    //Берем каакой-нибудь массив. к примеру вот:
    int my_array[] = {1, 2, 3, 4, 5, 6, 7};
    int size = sizeof(my_array) / sizeof(my_array[0]); 

    printf("Исходный массив:\n");
    print_array(my_array, size);

    reverse_array(my_array, size);

    printf("Развернутый массив:\n");
    print_array(my_array, size);

    return 0;
}
