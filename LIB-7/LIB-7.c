#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "matrix22.h"

void print_menu() {
    printf("\n--- МЕНЮ УПРАВЛЕНИЯ МАТРИЦЕЙ ---\n");
    printf("1. Ввести матрицу (клавиатура)\n");
    printf("2. Считать матрицу из файла\n");
    printf("3. Показать текущую матрицу\n");
    printf("4. Найти определитель и след\n");
    printf("5. Транспонировать\n");
    printf("6. Найти обратную матрицу\n");
    printf("7. Умножить на число\n");
    printf("8. Изменить конкретный элемент (Matrix22Element)\n");
    printf("9. Сбросить в ZERO или IDENTITY\n");
    printf("0. Выход\n");
    printf("Выберите действие: ");
}

int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    matrix22_t m = MATRIX22_IDENTITY; // Начальное состояние
    int choice = -1;
    char buffer[128];

    while (choice != 0) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // очистка буфера
            continue;
        }

        switch (choice) {
        case 1:
            printf("Введите матрицу в формате {{a,b},{c,d}}: ");

            int c_char;
            while ((c_char = getchar()) != '\n' && c_char != EOF);

            if (Matrix22Read(stdin, &m)) {
                printf("Успешно введено!\n");
            }
            else {
                printf("Ошибка синтаксиса!\n");
            }
            break;
        case 2:
            printf("Введите имя файла: ");
            char filename[256];
            scanf("%255s", filename);
            FILE* f = fopen(filename, "r");
            if (f) {
                if (Matrix22Read(f, &m)) printf("Данные загружены.\n");
                else printf("Ошибка формата в файле.\n");
                fclose(f);
            }
            else {
                printf("Не удалось открыть файл!\n");
            }
            break;

        case 3:
            Matrix22Format(&m, buffer, sizeof(buffer));
            printf("\nТекущая матрица: %s\n", buffer);
            break;

        case 4:
            printf("Определитель: %g\n", Matrix22Determinant(&m));
            printf("След: %g\n", Matrix22Trace(&m));
            break;

        case 5:
            m = Matrix22Transpose(&m);
            printf("Матрица транспонирована.\n");
            break;

        case 6:
        {
            matrix22_t inv;
            if (Matrix22Inverse(&m, &inv)) {
                m = inv;
                printf("Матрица заменена на обратную.\n");
            }
            else {
                printf("Ошибка: матрица вырождена (det=0).\n");
            }
        }
        break;

        case 7:
            printf("Введите число: ");
            double s;
            if (scanf("%lf", &s) == 1) {
                m = Matrix22MulDouble(&m, s);
                printf("Выполнено.\n");
            }
            break;

        case 8:
            printf("Введите строку (0-1) и столбец (0-1): ");
            int r, c;
            if (scanf("%d %d", &r, &c) == 2) {
                double* ptr = Matrix22Element(&m, r, c);
                if (ptr) {
                    printf("Текущее значение: %g. Введите новое: ", *ptr);
                    scanf("%lf", ptr); // Записываем прямо по адресу!
                    printf("Значение изменено.\n");
                }
                else {
                    printf("Неверные индексы!\n");
                }
            }
            break;

        case 9:
            printf("1 - Обнулить, 2 - Сделать единичной: ");
            int sub;
            scanf("%d", &sub);
            if (sub == 1) Matrix22SetZero(&m);
            else Matrix22SetIdentity(&m);
            break;

        case 0:
            printf("Выход...\n");
            break;

        default:
            printf("Неверный пункт меню.\n");
        }
    }

    return 0;
}