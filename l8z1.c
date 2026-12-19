#include <stdio.h>

float convert_currency(float rubles, int currency_code) {
    const float USD_RATE = 90.0;
    const float EUR_RATE = 100.0;
    const float CNY_RATE = 12.5;

    switch (currency_code) {
        case 1: 
            return rubles / USD_RATE; 
        case 2: 
            return rubles / EUR_RATE;
        case 3: 
            return rubles / CNY_RATE;
        default: 
            return -1.0; 
    }
}

int main() {
    float amount;
    int choice;

    printf("Введите сумму в рублях: ");
    if (scanf("%f", &amount) != 1) { 
        printf("Ошибка: введено не число\n");
        return 1;
    }

    printf("Выберите валюту для перевода:\n");
    printf("1. Доллары (USD)\n");
    printf("2. Евро (EUR)\n");
    printf("3. Юани (CNY)\n");
    printf("Ваш выбор: ");
    scanf("%d", &choice);

    float result = convert_currency(amount, choice);

    if (result != -1.0) {
        const char* currency_name = ""; 
        switch (choice) {
            case 1: currency_name = "USD"; break;
            case 2: currency_name = "EUR"; break;
            case 3: currency_name = "CNY"; break;
        }
        printf("%.2f RUB = %.2f %s\n", amount, result, currency_name);
    } else {
        printf("\nОшибка: выбран неверный код валюты\n");
    }

    return 0;
}
