#include <stdio.h>
#include <math.h>

#define N 10

typedef struct {
    double x1[N];
    double x2[N];
    double y[N];
} Dataset;

typedef struct {
    double beta0;
    double beta1;
    double beta2;
} Coefficients;

double mean(double arr[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

double predict(Coefficients coef, double x1, double x2) {
    return coef.beta0 + coef.beta1 * x1 + coef.beta2 * x2;
}

double mse(Dataset data, Coefficients coef) {
    double sum_sq_error = 0.0;
    for (int i = 0; i < N; i++) {
        double y_pred = predict(coef, data.x1[i], data.x2[i]);
        double error = data.y[i] - y_pred;
        sum_sq_error += error * error;
    }
    return sum_sq_error / N;
}

double r_sq(Dataset data, Coefficients coef) {
    double ss_mean = 0.0;
    double ss_pred = 0.0;
    double mean_y = mean(data.y, N);
    for (int i = 0; i < N; i++) {
        double y_pred = predict(coef, data.x1[i], data.x2[i]);
        ss_mean += (data.y[i] - mean_y) * (data.y[i] - mean_y);
        ss_pred += (data.y[i] - y_pred) * (data.y[i] - y_pred);
    }
    return 1.0 - ss_pred / ss_mean;
}

Coefficients linear_reg(Dataset data) {
    Coefficients coef;
    double mx1 = mean(data.x1, N);
    double mx2 = mean(data.x2, N);
    double my  = mean(data.y, N);

    double s11 = 0.0, s12 = 0.0, s22 = 0.0;
    double s1y = 0.0, s2y = 0.0;

    for (int i = 0; i < N; i++) {
        double dx1 = data.x1[i] - mx1;
        double dx2 = data.x2[i] - mx2;
        double dy  = data.y[i]  - my;

        s11 += dx1 * dx1;
        s12 += dx1 * dx2;
        s22 += dx2 * dx2;
        s1y += dx1 * dy;
        s2y += dx2 * dy;
    }

    double det = s11 * s22 - s12 * s12;

    if (fabs(det) < 1e-10) {
        coef.beta1 = 0.0;
        coef.beta2 = 0.0;
    } else {
        coef.beta1 = (s1y * s22 - s2y * s12) / det;
        coef.beta2 = (s11 * s2y - s12 * s1y) / det;
    }
    coef.beta0 = my - coef.beta1 * mx1 - coef.beta2 * mx2;
    return coef;
}

int main(void) {
    Dataset data = {
        .x1 = {22.1, 24.5, 26.8, 28.3, 30.1, 31.7, 33.2, 35.0, 36.8, 38.5},
        .x2 = {25,   32,   38,   45,   51,   58,   62,   67,   71,   76},
        .y  = {4.6,  4.9,  5.2,  5.5,  5.9,  6.2,  6.6,  7.0,  7.5,  8.1}
    };

    Coefficients a = linear_reg(data);
    printf("b0 = %.4f b1 = %.4f b2 = %.4f\n", a.beta0, a.beta1, a.beta2);
    printf("MSE = %.6f  R2 = %.6f\n", mse(data, a), r_sq(data, a));

    return 0;
}