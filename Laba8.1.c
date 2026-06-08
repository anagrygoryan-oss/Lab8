#include <stdio.h>
#include <stdlib.h>

void inputMatrix(int *matrix, int *n);
void printMatrix(int *matrix, int n);
void incrementMatrixElements(int *matrix, int n);

int main() {
    int n = 0;
    int A[100]; // Максимальний розмір матриці (наприклад, до 10х10)
    int choice;

    do {
        printf("\n-- ГОЛОВНЕ МЕНЮ --\n");
        printf("1. Ввести матрицю з клавіатури\n");
        printf("2. Збільшити кожен елемент матриці на 2 та вивести результат\n");
        printf("0. Вийти з програми\n");
        printf("Ваш вибір: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                inputMatrix(A, &n);
                break;

            case 2:
                if (n == 0) {
                    printf("\nПомилка: Спочатку введіть матрицю (пункт 1).\n");
                } else {
                    printf("\nПочаткова матриця:\n");
                    printf("-----------------\n");
                    printMatrix(A, n);
                     printf("-----------------\n");

                    incrementMatrixElements(A, n);

                    printf("\nРезультат (елементи збільшено на 2):\n");
                     printf("-----------------\n");
                    printMatrix(A, n);
                     printf("-----------------\n");
                }
                break;

            case 0:
                printf("Вихід з програми\n");
                break;

            default:
                printf("Невірний вибір!\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

// Функція для введення розмірності та елементів матриці
void inputMatrix(int *matrix, int *n) {
    printf("Введіть розмірність матриці n (nxn): ");
    scanf("%d", n);

    if (*n <= 0) {
        printf("Помилка: розмірність повинна бути більшою за 0\n");
        *n = 0;
    } else {
        printf("Введіть елементи матриці (%d x %d):\n", *n, *n);
        for (int i = 0; i < *n; i++) {
            for (int j = 0; j < *n; j++) {
                printf("A[%d][%d] = ", i, j);
                // Використовуємо арифметику вказівників для зміщення в одновимірному масиві
                scanf("%d", (matrix + i * (*n) + j));
            }
        }
    }
}

// Функція для виведення матриці на екран
void printMatrix(int *matrix, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", *(matrix + i * n + j));
        }
        printf("\n");
    }
}

// Функція для збільшення кожного елемента матриці на 2 за допомогою вказівників
void incrementMatrixElements(int *matrix, int n) {
    int totalElements = n * n;
    for (int i = 0; i < totalElements; i++) {
        *(matrix + i) += 2; 
    }
}