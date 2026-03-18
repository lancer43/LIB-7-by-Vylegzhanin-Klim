#ifndef MATRIX22_H
#define MATRIX22_H

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

typedef struct {
    double a; // элемент 0 0
    double b; // элемент 0 1
    double c; // элемент 1 0
    double d; // элемент 1 1
} matrix22_t;

// константа нулевой матрицы
extern const matrix22_t MATRIX22_ZERO;

// константа единичной матрицы
extern const matrix22_t MATRIX22_IDENTITY;

// создание матрицы 2х2 из четырёх элементов
matrix22_t Matrix22Create(double a, double b, double c, double d);

// заполнение матрицы нулями
void Matrix22SetZero(matrix22_t* m);

// заполнение матрицы как единичной
void Matrix22SetIdentity(matrix22_t* m);

// сложение двух матриц
// сложение поэлементное, т.е. a1 + a2, b1 + b2 и т.д.
matrix22_t Matrix22Add(const matrix22_t* a, const matrix22_t* b);

// вычитание двух матриц
// вычитание поэлементное, т.е. a1 - a2, b1 - b2 и т.д.
matrix22_t Matrix22Sub(const matrix22_t* a, const matrix22_t* b);

// перемножение двух матриц
// перемножаем по правилу "строка на столбец"
// т.е. если C = A * B, то
// c11 = a11 * b11 + a12 * b21
// c12 = a11 * b12 + a12 * b22
// c21 = a21 * b11 + a22 * b21
// c22 = a21 * b12 + a22 * b22
matrix22_t Matrix22Mul(const matrix22_t* a, const matrix22_t* b);

// умножение матрицы на скаляр
// умножение происходит поэлементно
// *m - указатель на матрицу 
// scalar - скалярный множитель
matrix22_t Matrix22MulDouble(const matrix22_t* m, double scalar);

// вычисление определителя матрицы
// возвращает значение определителя типа double
double Matrix22Determinant(const matrix22_t* m);

// вычисление следа матрицы (сумма диагональных элементов)
// возвращает a + d
double Matrix22Trace(const matrix22_t* m);

// вычисление обратной матрицы
// result - указатель на матрицу
// возвращает 1, если обратная матрица успешно найдена (определитель != 0)
// возвращает 0, если матрица вырождена (определитель = 0, не имеет обратной матрицы)
// в случае отсутствия обратной матрицы result не изменится
int Matrix22Inverse(const matrix22_t* m, matrix22_t* result);

// транспонирование матрицы
matrix22_t Matrix22Transpose(const matrix22_t* m);

// возврат элемента матрицы по индексам
// row - индекс строки 
// col - индекс столбца
double Matrix22Element(const matrix22_t* m, int row, int col);

// парсинг строки
// преобразование строки в матрицу
// ожидаемый формат ввода: "{{1, 2}, {3, 4}}"
// str - строка для парсинга
// result - указатель на структуру с полученной матрицей
// возвращает 1 в случае успеха, иначе 0
int Matrix22Parse(const char* str, matrix22_t* result);

// запись матрицы в строковом виде
// на вход получает матрицу, на выходе получаем формат:
// "{{1, 2}, {3, 4}}"
// buffer - буфер для записи строки
// size - размер буфера
void Matrix22Format(const matrix22_t* m, char* buffer, size_t size);

// чтение матрицы из потока
// stream - поток
// result - указатель на структуру для результата
// возвращает 1 в случае успеха, иначе 0
int Matrix22Read(FILE* stream, matrix22_t* result);

// запись матрицы в поток
// stream - поток
void Matrix22Write(FILE* stream, const matrix22_t* m);

#endif // MATRIX22_H