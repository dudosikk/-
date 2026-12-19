#include <stdio.h>

int main(void) {
    double a[1000];
    int count = 0;
    double num;
    char ch;

    while (scanf("%lf%c", &num, &ch) >= 1) {
        if (count < 1000) {
            a[count] = num;
            count++;
        } else {
            return 1;
        }

        if (ch == '\n') {
            break;
        }
    }

    if (count < 2) {
        return 1;
    }

    double min_val = a[0];
    double max_val = a[0];
    for (int i = 1; i < count; i++) {
        if (a[i] < min_val) min_val = a[i];
        if (a[i] > max_val) max_val = a[i];
    }

    if (min_val == max_val) {
        return 1;
    }

    int p = 0;
    int val = 1;
    while (val < count) {
        val *= 2;
        p++;
    }
    int k = p + 1;

    double width = (max_val - min_val) / k;

    printf("n = %d, корзин: %d, ширина: %.3f\n", count, k, width);

    int bins[20] = {0};

    for (int i = 0; i < count; i++) {
        int idx = (int)((a[i] - min_val) / width);
        if (idx >= k) {
            idx = k - 1;
        }
        bins[idx]++;
    }

    for (int i = 0; i < k; i++) {
        double low = min_val + i * width;
        double high = min_val + (i + 1) * width;

        if (i == k - 1) {
            printf("[ %.2f; %.2f] %d ", low, high, bins[i]);
        } else {
            printf("[ %.2f; %.2f) %d ", low, high, bins[i]);
        }

        for (int j = 0; j < bins[i]; j++) {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}
