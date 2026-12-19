#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int n;      // количество наблюдений
    int p;      // количество признаков
    double **X;// матрица признаков n x p (X[i][k])
    double *y;  // вектор ответов
} Dataset;

typedef struct {
    double beta0;
    double *beta; 
} Coefficients;

double mean(const double *arr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

double predict(Coefficients coef, const double *x, int p) {
    double y_pred = coef.beta0;
    for (int k = 0; k < p; k++) {
        y_pred += coef.beta[k] * x[k];
    }
    return y_pred;
}

void mat_print(const char *name, double **M, int rows, int cols) {
    printf("%s:\n", name);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%10.4f ", M[i][j]);
        }
        printf("\n");
    }
}

void vec_print(const char *name, double *v, int size) {
    printf("%s:\n", name);
    for (int i = 0; i < size; i++) {
        printf("%10.4f\n", v[i]);
    }
}

int gauss_solve(double **A, double *b, double *x, int p) {
    double **M = malloc(p * sizeof(double *));
    for (int i = 0; i < p; i++) {
        M[i] = malloc((p + 1) * sizeof(double));
        for (int j = 0; j < p; j++) M[i][j] = A[i][j];
        M[i][p] = b[i];
    }

    for (int i = 0; i < p; i++) {
        int max_row = i;
        for (int k = i + 1; k < p; k++) {
            if (fabs(M[k][i]) > fabs(M[max_row][i])) {
                max_row = k;
            }
        }
        
        if (fabs(M[max_row][i]) < 1e-12) {
            for (int k = 0; k < p; k++) free(M[k]);
            free(M);
            return 0; 
        }

        if (max_row != i) {
            for (int j = i; j <= p; j++) {
                double temp = M[i][j];
                M[i][j] = M[max_row][j];
                M[max_row][j] = temp;
            }
        }

        for (int k = i + 1; k < p; k++) {
            double factor = M[k][i] / M[i][i];
            for (int j = i; j <= p; j++) {
                M[k][j] -= factor * M[i][j];
            }
        }
    }

    for (int i = p - 1; i >= 0; i--) {
        double sum = 0.0;
        for (int j = i + 1; j < p; j++) {
            sum += M[i][j] * x[j];
        }
        x[i] = (M[i][p] - sum) / M[i][i];
    }

    for (int k = 0; k < p; k++) free(M[k]);
    free(M);
    return 1;
}

Coefficients linear_reg(Dataset data) {
    int n = data.n;
    int p = data.p;
    Coefficients coef;
    coef.beta = malloc(p * sizeof(double));

    double *mx = malloc(p * sizeof(double));
    for (int k = 0; k < p; k++) {
        double sum = 0.0;
        for (int i = 0; i < n; i++) sum += data.X[i][k];
        mx[k] = sum / n;
    }
    double my = mean(data.y, n);

    double **S = malloc(p * sizeof(double *));
    for (int i = 0; i < p; i++) S[i] = malloc(p * sizeof(double));
    double *b = malloc(p * sizeof(double));

    for (int k = 0; k < p; k++) {
        for (int j = k; j < p; j++) {
            double s = 0.0;
            for (int i = 0; i < n; i++) {
                s += (data.X[i][k] - mx[k]) * (data.X[i][j] - mx[j]);
            }
            S[k][j] = S[j][k] = s;
        }
        double s = 0.0;
        for (int i = 0; i < n; i++) {
            s += (data.X[i][k] - mx[k]) * (data.y[i] - my);
        }
        b[k] = s;
    }


    if (!gauss_solve(S, b, coef.beta, p)) {
        fprintf(stderr, "Ошибка: матрица вырождена!\n");
    }

    coef.beta0 = my;
    for (int k = 0; k < p; k++) {
        coef.beta0 -= coef.beta[k] * mx[k];
    }

    for (int i = 0; i < p; i++) free(S[i]);
    free(S);
    free(b);
    free(mx);

    return coef;
}

int main(void) {
    int n, p;
    FILE *f = fopen("data2.txt", "r");
    if (!f) {
        fprintf(stderr, "Cannot open data.txt\n");
        return 1;
    }

    if (fscanf(f, "%d %d", &n, &p) != 2 || n <= 0 || p <= 0) {
        fprintf(stderr, "Invalid n or p\n");
        fclose(f);
        return 1;
    }

    Dataset data;
    data.n = n;
    data.p = p;
    data.X = malloc(n * sizeof(double *));
    data.y = malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        data.X[i] = malloc(p * sizeof(double));
        for (int k = 0; k < p; k++) {
            if (fscanf(f, "%lf", &data.X[i][k]) != 1) {
                fprintf(stderr, "Invalid data\n");
                return 1;
            }
        }
        if (fscanf(f, "%lf", &data.y[i]) != 1) {
            fprintf(stderr, "Invalid data\n");
            return 1;
        }
    }
    fclose(f);

    Coefficients a = linear_reg(data);

    printf("b0 = %.4f\n", a.beta0);
    for (int k = 0; k < p; k++) {
        printf("b%d = %.4f\n", k + 1, a.beta[k]);
    }

    double mse_sum = 0.0;
    double ss_mean = 0.0;
    double my = mean(data.y, n);
    for (int i = 0; i < n; i++) {
        double y_pred = predict(a, data.X[i], p);
        double err = data.y[i] - y_pred;
        mse_sum += err * err;
        ss_mean += (data.y[i] - my) * (data.y[i] - my);
    }
    printf("MSE = %.6f  R2 = %.6f\n", mse_sum / n, 1.0 - mse_sum / ss_mean);

    free(a.beta);
    for (int i = 0; i < n; i++) free(data.X[i]);
    free(data.X);
    free(data.y);

    return 0;
}