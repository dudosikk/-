#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double *x1;
    double *x2;
    double *y;
} Dataset;

typedef struct {
    double beta0;
    double beta1;
    double beta2;
} Coefficients;

double mean(const double *arr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

double predict(Coefficients coef, double x1, double x2) {
    return coef.beta0 + coef.beta1 * x1 + coef.beta2 * x2;
}

double mse(const double *y, const double *yhat, int n) {
    double sum_sq_error = 0.0;
    for (int i = 0; i < n; i++) {
        double error = y[i] - yhat[i];
        sum_sq_error += error * error;
    }
    return sum_sq_error / n;
}

double r_sq(const double *y, const double *yhat, int n) {
    double ss_mean = 0.0;
    double ss_pred = 0.0;
    double mean_y = mean(y, n);
    for (int i = 0; i < n; i++) {
        ss_mean += (y[i] - mean_y) * (y[i] - mean_y);
        ss_pred += (y[i] - yhat[i]) * (y[i] - yhat[i]);
    }
    return 1.0 - ss_pred / ss_mean;
}

Coefficients linear_reg(const double *x1, const double *x2, const double *y, int n) {
    Coefficients coef;
    double mx1 = mean(x1, n);
    double mx2 = mean(x2, n);
    double my  = mean(y, n);

    double s11 = 0.0, s12 = 0.0, s22 = 0.0;
    double s1y = 0.0, s2y = 0.0;

    for (int i = 0; i < n; i++) {
        double dx1 = x1[i] - mx1;
        double dx2 = x2[i] - mx2;
        double dy  = y[i]  - my;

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
    int n;
    FILE *f = fopen("data.txt", "r");
    if (!f) {
        fprintf(stderr, "Cannot open data.txt\n");
        return 1;
    }

    if (fscanf(f, "%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid n\n");
        fclose(f);
        return 1;
    }

    Dataset data;
    data.x1 = malloc(n * sizeof(double));
    data.x2 = malloc(n * sizeof(double));
    data.y  = malloc(n * sizeof(double));
    if (!data.x1 || !data.x2 || !data.y) {
        fprintf(stderr, "Memory allocation failed\n");
        free(data.x1); free(data.x2); free(data.y);
        fclose(f);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%lf %lf %lf", &data.x1[i], &data.x2[i], &data.y[i]) != 3) {
            fprintf(stderr, "Invalid data at line %d\n", i + 2);
            free(data.x1); free(data.x2); free(data.y);
            fclose(f);
            return 1;
        }
    }
    fclose(f);

    Coefficients a = linear_reg(data.x1, data.x2, data.y, n);

    double *yhat = malloc(n * sizeof(double));
    if (!yhat) {
        fprintf(stderr, "Memory allocation failed\n");
        free(data.x1); free(data.x2); free(data.y);
        return 1;
    }
    for (int i = 0; i < n; i++) {
        yhat[i] = predict(a, data.x1[i], data.x2[i]);
    }

    printf("b0 = %.4f b1 = %.4f b2 = %.4f\n", a.beta0, a.beta1, a.beta2);
    printf("MSE = %.6f  R2 = %.6f\n", mse(data.y, yhat, n), r_sq(data.y, yhat, n));

    if (n == 10) {
        double tol = 1e-4;
        double b0_ref = -2.9659; 
        double b1_ref = 0.3930; 
        double b2_ref = -0.0561;
        
        if (fabs(a.beta0 - b0_ref) > tol ||
            fabs(a.beta1 - b1_ref) > tol ||
            fabs(a.beta2 - b2_ref) > tol) {
            fprintf(stderr, "Warning: coefficients do not match expected (n=10)\n");
        } else {
            printf("Проверка пройдена: результаты совпадают с эталонными.\n");
        }
    }

    free(yhat);
    free(data.x1);
    free(data.x2);
    free(data.y);
    return 0;
}