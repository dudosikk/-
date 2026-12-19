#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define INPUT_NODES 2
#define HIDDEN_NODES 8
#define OUTPUT_NODES 1
#define EPSILON 1e-12

/* Структура для хранения одного объекта (точки на плоскости) */
typedef struct {
    double x[INPUT_NODES];
    int label;
} Sample;

/* Структура многослойного персептрона */
typedef struct {
    int num_inputs;
    int num_hidden;
    int num_outputs;

    double **w_hidden;  /* Матрица весов скрытого слоя [num_hidden][num_inputs] */
    double *b_hidden;   /* Вектор сдвигов скрытого слоя [num_hidden] */
    double *w_output;   /* Вектор весов выходного слоя [num_hidden] */
    double b_output;    /* Сдвиг выходного нейрона */

    double *h_out;      /* Выходы скрытого слоя */
    double y_pred;      /* Предсказанная вероятность */
} MLP;

/* Сигмоида и ее производная */
double sigmoid(double z) {
    return 1.0 / (1.0 + exp(-z));
}

double sigmoid_derivative_from_out(double a) {
    return a * (1.0 - a);
}

/* Генерация случайного числа в диапазоне [min, max] */
double rand_range(double min, double max) {
    return min + ((double)rand() / RAND_MAX) * (max - min);
}

/* Создание и инициализация нейросети с динамическим выделением памяти */
MLP* create_mlp(int num_inputs, int num_hidden) {
    MLP *net = (MLP*)malloc(sizeof(MLP));
    if (!net) return NULL;

    net->num_inputs = num_inputs;
    net->num_hidden = num_hidden;
    net->num_outputs = OUTPUT_NODES;

    net->w_hidden = (double**)malloc(num_hidden * sizeof(double*));
    net->b_hidden = (double*)malloc(num_hidden * sizeof(double));
    net->w_output = (double*)malloc(num_hidden * sizeof(double));
    net->h_out    = (double*)malloc(num_hidden * sizeof(double));

    for (int k = 0; k < num_hidden; k++) {
        net->w_hidden[k] = (double*)malloc(num_inputs * sizeof(double));
        for (int j = 0; j < num_inputs; j++) {
            net->w_hidden[k][j] = rand_range(-1.0, 1.0);
        }
        net->b_hidden[k] = rand_range(-0.5, 0.5);
        net->w_output[k] = rand_range(-1.0, 1.0);
    }
    net->b_output = rand_range(-0.5, 0.5);

    return net;
}

/* Освобождение динамической памяти */
void free_mlp(MLP *net) {
    if (!net) return;
    for (int k = 0; k < net->num_hidden; k++) {
        free(net->w_hidden[k]);
    }
    free(net->w_hidden);
    free(net->b_hidden);
    free(net->w_output);
    free(net->h_out);
    free(net);
}

/* Прямой проход (Forward Pass) */
double forward(MLP *net, const double *x) {
    for (int k = 0; k < net->num_hidden; k++) {
        double z = net->b_hidden[k];
        for (int j = 0; j < net->num_inputs; j++) {
            z += net->w_hidden[k][j] * x[j];
        }
        net->h_out[k] = sigmoid(z);
    }

    double z_out = net->b_output;
    for (int k = 0; k < net->num_hidden; k++) {
        z_out += net->w_output[k] * net->h_out[k];
    }
    net->y_pred = sigmoid(z_out);
    return net->y_pred;
}

/* Бинарная кросс-энтропия (Log-Loss) */
double binary_cross_entropy(double y_pred, int y_true) {
    if (y_pred < EPSILON) y_pred = EPSILON;
    if (y_pred > 1.0 - EPSILON) y_pred = 1.0 - EPSILON;
    return -(y_true * log(y_pred) + (1 - y_true) * log(1.0 - y_pred));
}

/* Один шаг обратного распространения ошибки и обновления весов */
void train_step(MLP *net, const double *x, int y_true, double lr) {
    forward(net, x);

    /* Градиент выходного слоя: delta^(2) = y_pred - y_true */
    double delta_out = net->y_pred - (double)y_true;

    /* Градиенты скрытого слоя */
    double *delta_hidden = (double*)malloc(net->num_hidden * sizeof(double));
    for (int k = 0; k < net->num_hidden; k++) {
        delta_hidden[k] = delta_out * net->w_output[k] * sigmoid_derivative_from_out(net->h_out[k]);
    }

    /* Обновление весов и сдвига выходного слоя */
    for (int k = 0; k < net->num_hidden; k++) {
        net->w_output[k] -= lr * delta_out * net->h_out[k];
    }
    net->b_output -= lr * delta_out;

    /* Обновление весов и сдвигов скрытого слоя */
    for (int k = 0; k < net->num_hidden; k++) {
        for (int j = 0; j < net->num_inputs; j++) {
            net->w_hidden[k][j] -= lr * delta_hidden[k] * x[j];
        }
        net->b_hidden[k] -= lr * delta_hidden[k];
    }

    free(delta_hidden);
}

/* Генерация выборки: попадание точки в круг радиуса R = 1.0 */
void generate_circle_dataset(Sample *data, int count, double radius) {
    for (int i = 0; i < count; i++) {
        double x1 = rand_range(-1.5, 1.5);
        double x2 = rand_range(-1.5, 1.5);
        data[i].x[0] = x1;
        data[i].x[1] = x2;
        data[i].label = (x1 * x1 + x2 * x2 < radius * radius) ? 1 : 0;
    }
}

/* Перемешивание выборки (алгоритм Фишера-Йетса) */
void shuffle_dataset(Sample *data, int count) {
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Sample temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }
}

/* Оценка модели: матрица ошибок и метрики качества */
void evaluate_model(MLP *net, const Sample *test_data, int test_count, double threshold) {
    int tp = 0, tn = 0, fp = 0, fn = 0;
    double total_loss = 0.0;

    for (int i = 0; i < test_count; i++) {
        double prob = forward(net, test_data[i].x);
        total_loss += binary_cross_entropy(prob, test_data[i].label);
        int pred_class = (prob >= threshold) ? 1 : 0;

        if (pred_class == 1 && test_data[i].label == 1) tp++;
        else if (pred_class == 0 && test_data[i].label == 0) tn++;
        else if (pred_class == 1 && test_data[i].label == 0) fp++;
        else if (pred_class == 0 && test_data[i].label == 1) fn++;
    }

    double accuracy  = (double)(tp + tn) / test_count;
    double precision = (tp + fp > 0) ? (double)tp / (tp + fp) : 0.0;
    double recall    = (tp + fn > 0) ? (double)tp / (tp + fn) : 0.0;
    double f1_score  = (precision + recall > 0) ? 2.0 * precision * recall / (precision + recall) : 0.0;

    printf("\nРЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ (N = %d)\n", test_count);
    printf("Средняя ошибка (Log-Loss): %.4f\n", total_loss / test_count);
    printf("\nМатрица ошибок (Confusion Matrix):\n");
    printf("                 Предсказано 1 | Предсказано 0\n");
    printf("Истинный класс 1 |     TP = %-3d |     FN = %-3d\n", tp, fn);
    printf("Истинный класс 0 |     FP = %-3d |     TN = %-3d\n", fp, tn);
    printf("\nМетрики качества:\n");
    printf("Accuracy  (Доля верных ответов) : %.2f%%\n", accuracy * 100.0);
    printf("Precision (Точность)             : %.4f\n", precision);
    printf("Recall    (Полнота)              : %.4f\n", recall);
    printf("F1-score  (F1-мера)              : %.4f\n", f1_score);
}

int main(void) {
    /* Фиксируем seed для воспроизводимости экспериментов в курсовой */
    srand(42);

    const int train_size = 400;
    const int test_size  = 100;
    const double radius  = 1.0;
    const int epochs     = 1000;
    const double lr      = 0.05;

    Sample *train_data = (Sample*)malloc(train_size * sizeof(Sample));
    Sample *test_data  = (Sample*)malloc(test_size * sizeof(Sample));

    generate_circle_dataset(train_data, train_size, radius);
    generate_circle_dataset(test_data, test_size, radius);

    MLP *net = create_mlp(INPUT_NODES, HIDDEN_NODES);
    if (!net) {
        fprintf(stderr, "Ошибка выделения памяти!\n");
        return 1;
    }

    printf("Обучение многослойного персептрона (2 -> %d -> 1)...\n", HIDDEN_NODES);
    printf("Эпоха | Средний Log-Loss\n");
    printf("------+-----------------\n");

    for (int epoch = 1; epoch <= epochs; epoch++) {
        shuffle_dataset(train_data, train_size);
        double epoch_loss = 0.0;

        for (int i = 0; i < train_size; i++) {
            double prob = forward(net, train_data[i].x);
            epoch_loss += binary_cross_entropy(prob, train_data[i].label);
            train_step(net, train_data[i].x, train_data[i].label, lr);
        }

        if (epoch == 1 || epoch % 100 == 0) {
            printf("%5d | %.6f\n", epoch, epoch_loss / train_size);
        }
    }

    evaluate_model(net, test_data, test_size, 0.5);

    /* Проверка на нескольких контрольных точках */
    printf("\nПримеры предсказаний на контрольных точках:\n");
    double probe_points[4][2] = {{0.0, 0.0}, {0.5, 0.5}, {1.0, 1.0}, {-1.2, 0.8}};
    for (int i = 0; i < 4; i++) {
        double p = forward(net, probe_points[i]);
        printf("Точка (%5.2f, %5.2f) -> P(y=1) = %.4f -> Класс: %d\n",
               probe_points[i][0], probe_points[i][1], p, (p >= 0.5) ? 1 : 0);
    }

    free_mlp(net);
    free(train_data);
    free(test_data);
    return 0;
}
