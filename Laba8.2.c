#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void fillArray(int *arr, int *n);
void printArray(int *arr, int n);
int calculateSumOddIndices(int *arr, int n);
int calculateSumBetweenPositives(int *arr, int n);

int main() {
    int n = 0;
    int a[100];
    int choice;

    srand(time(NULL));

    do {
        printf("\n--- ГОЛОВНЕ МЕНЮ ---\n");
        printf("1. Згенерувати масив [-100; 100]\n");
        printf("2. Обчислити результати (Варіант 10)\n");
        printf("0. Вихід\n");
        printf("Ваш вибір: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fillArray(a, &n);
                printArray(a, n);
                break;

            case 2:
                if (n == 0) {
                    printf("Помилка: Масив ще не створено!\n");
                } else {
                    int sumOdd = calculateSumOddIndices(a, n);
                    printf("1) Сума елементів з непарними номерами: %d\n", sumOdd);

                    int sumBetween = calculateSumBetweenPositives(a, n);
                    // Перевірка виконується всередині функції, але виводимо результат тут
                    printf("2) Сума елементів між першим і другим додатними: %d\n", sumBetween);
                }
                break;

            case 0:
                printf("Програма завершена\n");
                break;

            default:
                printf("Невірний пункт.\n");
        }
    } while (choice != 0);

    return 0;
}

void fillArray(int *arr, int *n) {
    printf("Введіть кількість елементів: ");
    scanf("%d", n);

    for (int i = 0; i < *n; i++) {
        *(arr + i) = rand() % 201 - 100; // Генерація від -100 до 100
    }
}

void printArray(int *arr, int n) {
    printf("Елементи масиву: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

// 1) Функція для обчислення суми елементів з непарними номерами (індекси 1, 3, 5...)
int calculateSumOddIndices(int *arr, int n) {
    int sum = 0;
    for (int i = 1; i < n; i += 2) {
        sum += *(arr + i);
    }
    return sum;
}

// 2) Функція для обчислення суми елементів між першим і другим додатними елементами
int calculateSumBetweenPositives(int *arr, int n) {
    int firstIdx = -1;
    int secondIdx = -1;

    // Шукаємо індекси перших двох додатних чисел
    for (int i = 0; i < n; i++) {
        if (*(arr + i) > 0) {
            if (firstIdx == -1) {
                firstIdx = i;
            } else {
                secondIdx = i;
                break; // Другий знайдено, перериваємо пошук
            }
        }
    }

    // Якщо не знайшли обох додатних елементів
    if (firstIdx == -1 || secondIdx == -1) {
        printf("[Зауваження: Не знайдено двох додатних елементів] -> ");
        return 0;
    }

    // Якщо вони стоять впритул один до одного (наприклад, індекси 2 і 3), між ними нічого немає
    if (secondIdx - firstIdx <= 1) {
        printf("[Зауваження: Між додатними елементами немає чисел] -> ");
        return 0;
    }

    int sum = 0;
    // Рахуємо суму строго МІЖ ними (отже, починаємо з firstIdx + 1 і йдемо до secondIdx)
    for (int i = firstIdx + 1; i < secondIdx; i++) {
        sum += *(arr + i);
    }

    return sum;
}