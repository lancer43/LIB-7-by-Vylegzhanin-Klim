#include <stdio.h>
#include <locale.h>
#include "matrix22.h"

// просто вспомогательная функция
void print_matrix(const char* name, const matrix22_t* m) {
    char buffer[128];
    Matrix22Format(m, buffer, sizeof(buffer));
    printf("%s = %s\n", name, buffer);
}

int main() {
    setlocale(LC_ALL, "Russian");

    printf("демонстрация работы с матрицами 2x2\n\n");

    // константы
    printf("константы:\n");
    print_matrix("MATRIX22_ZERO", &MATRIX22_ZERO);
    print_matrix("MATRIX22_IDENTITY", &MATRIX22_IDENTITY);
    printf("\n");

    // создание и установка
    printf("создание и установка:\n");
    matrix22_t m1 = Matrix22Create(1, 2, 3, 4);
    print_matrix("m1 (Create)", &m1);

    matrix22_t m2;
    Matrix22SetZero(&m2);
    print_matrix("m2 (SetZero)", &m2);

    Matrix22SetIdentity(&m2);
    print_matrix("m2 (SetIdentity)", &m2);
    printf("\n");

    // арифметика
    printf("арифметические операции:\n");
    matrix22_t a = Matrix22Create(1, 2, 3, 4);
    matrix22_t b = Matrix22Create(5, 6, 7, 8);
    print_matrix("a", &a);
    print_matrix("b", &b);

    matrix22_t sum = Matrix22Add(&a, &b);
    print_matrix("a + b", &sum);

    matrix22_t diff = Matrix22Sub(&a, &b);
    print_matrix("a - b", &diff);

    matrix22_t prod = Matrix22Mul(&a, &b);
    print_matrix("a * b", &prod);

    matrix22_t prod_scalar = Matrix22MulDouble(&a, 2.5);
    print_matrix("a * 2.5", &prod_scalar);
    printf("\n");

    // свойства матриц
    printf("свойства матриц:\n");
    print_matrix("a", &a);
    printf("det(a) = %g\n", Matrix22Determinant(&a));
    printf("trace(a) = %g\n", Matrix22Trace(&a));

    matrix22_t a_trans = Matrix22Transpose(&a);
    print_matrix("transpose(a)", &a_trans);
    printf("\n");

    // обратная матрица
    printf("обратная матрица:\n");
    matrix22_t inv;
    if (Matrix22Inverse(&a, &inv)) {
        print_matrix("a", &a);
        print_matrix("inv(a)", &inv);
        matrix22_t check = Matrix22Mul(&a, &inv);
        print_matrix("a * inv(a) (should be I)", &check);
    }
    else {
        printf("матрица a вырождена, обратной нет.\n");
    }

    // проверка вырожденной матрицы
    matrix22_t singular = Matrix22Create(1, 2, 2, 4);
    printf("\nвырожденная матрица:\n");
    print_matrix("singular", &singular);
    if (!Matrix22Inverse(&singular, &inv)) {
        printf("обратной матрицы не существует (det = 0).\n");
    }
    printf("\n");

    // доступ к элементу
    printf("доступ к элементу:\n");
    printf("a[0][0] = %g\n", Matrix22Element(&a, 0, 0));
    printf("a[0][1] = %g\n", Matrix22Element(&a, 0, 1));
    printf("a[1][0] = %g\n", Matrix22Element(&a, 1, 0));
    printf("a[1][1] = %g\n", Matrix22Element(&a, 1, 1));
    printf("\n");

    // парсинг и форматирование
    printf("парсинг и форматирование:\n");
    setlocale(LC_NUMERIC, "C"); // меняем кодировку чтобы запятые корректно читались
    const char* test_str = "{{9,8},{7,6}}";
    matrix22_t parsed;

    if (Matrix22Parse(test_str, &parsed)) {
        printf("парсинг строки \"%s\":\n", test_str);
        print_matrix("parsed", &parsed);

        char buffer[128];
        Matrix22Format(&parsed, buffer, sizeof(buffer));
        printf("форматирование обратно: %s\n", buffer);
    }
    else {
        printf("ошибка парсинга!\n");
    }
    
    printf("\n");

    // чтение и запись
    printf("чтение и запись (ввод с клавиатуры):\n");
    printf("введите матрицу в формате {{1,2},{3,4}}: ");
    matrix22_t user_input;
    if (Matrix22Read(stdin, &user_input)) {
        printf("вы ввели: ");
        Matrix22Write(stdout, &user_input);
        printf("\n");
    }
    else {
        printf("ошибка ввода.\n");
    }

    return 0;
}