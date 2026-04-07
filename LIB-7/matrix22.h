/**
 * @file matrix22.h
 * @brief Библиотека для работы с матрицами 2x2.
 * * Содержит определение типа matrix22_t и функции для выполнения
 * основных математических операций, а также ввода/вывода.
 */

#ifndef MATRIX22_H
#define MATRIX22_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

 /**
  * @brief Структура, описывающая матрицу 2x2.
  */
typedef struct {
    double a; /**< Элемент [0][0] */
    double b; /**< Элемент [0][1] */
    double c; /**< Элемент [1][0] */
    double d; /**< Элемент [1][1] */
} matrix22_t;

/** @brief Константа нулевой матрицы */
extern const matrix22_t MATRIX22_ZERO;

/** @brief Константа единичной матрицы */
extern const matrix22_t MATRIX22_IDENTITY;

/**
 * @brief Создание матрицы 2х2 из четырёх элементов.
 * @param a Элемент [0][0]
 * @param b Элемент [0][1]
 * @param c Элемент [1][0]
 * @param d Элемент [1][1]
 * @return Созданная матрица типа matrix22_t
 */
matrix22_t Matrix22Create(double a, double b, double c, double d);

/**
 * @brief Заполнение матрицы нулями.
 * @param m Указатель на матрицу
 */
void Matrix22SetZero(matrix22_t* m);

/**
 * @brief Заполнение матрицы как единичной.
 * @param m Указатель на матрицу
 */
void Matrix22SetIdentity(matrix22_t* m);

/**
 * @brief Сложение двух матриц.
 * @param a Указатель на первую матрицу
 * @param b Указатель на вторую матрицу
 * @return Результат сложения
 */
matrix22_t Matrix22Add(const matrix22_t* a, const matrix22_t* b);

/**
 * @brief Вычитание двух матриц.
 * @param a Указатель на первую матрицу
 * @param b Указатель на вторую матрицу
 * @return Результат вычитания
 */
matrix22_t Matrix22Sub(const matrix22_t* a, const matrix22_t* b);

/**
 * @brief Перемножение двух матриц.
 * @param a Указатель на первую матрицу
 * @param b Указатель на вторую матрицу
 * @return Результат перемножения
 */
matrix22_t Matrix22Mul(const matrix22_t* a, const matrix22_t* b);

/**
 * @brief Умножение матрицы на скаляр.
 * @param m Указатель на матрицу
 * @param scalar Скалярный множитель
 * @return Результат умножения
 */
matrix22_t Matrix22MulDouble(const matrix22_t* m, double scalar);

/**
 * @brief Вычисление определителя матрицы.
 * @param m Указатель на матрицу
 * @return Значение определителя
 */
double Matrix22Determinant(const matrix22_t* m);

/**
 * @brief Вычисление следа матрицы.
 * @param m Указатель на матрицу
 * @return Значение следа (сумма диагональных элементов)
 */
double Matrix22Trace(const matrix22_t* m);

/**
 * @brief Вычисление обратной матрицы.
 * @param m Указатель на исходную матрицу
 * @param result Указатель на матрицу для записи результата
 * @return 1 при успехе, 0 если матрица вырождена
 */
int Matrix22Inverse(const matrix22_t* m, matrix22_t* result);

/**
 * @brief Транспонирование матрицы.
 * @param m Указатель на матрицу
 * @return Транспонированная матрица
 */
matrix22_t Matrix22Transpose(const matrix22_t* m);

/**
 * @brief Доступ к элементу матрицы по индексам.
 * * Возвращает указатель на элемент, что позволяет его изменять.
 * @param m Указатель на матрицу
 * @param row Индекс строки (0 или 1)
 * @param col Индекс столбца (0 или 1)
 * @return Указатель на элемент или NULL, если индексы неверны
 */
double* Matrix22Element(matrix22_t* m, int row, int col);

/**
 * @brief Парсинг строки в матрицу.
 * @param str Строка для парсинга (формат "{{1, 2}, {3, 4}}")
 * @param result Указатель на структуру для записи результата
 * @return 1 при успехе, 0 при ошибке
 */
int Matrix22Parse(const char* str, matrix22_t* result);

/**
 * @brief Форматирование матрицы в строку.
 * @param m Указатель на матрицу
 * @param buffer Буфер для записи строки
 * @param size Размер буфера
 */
void Matrix22Format(const matrix22_t* m, char* buffer, size_t size);

/**
 * @brief Чтение матрицы из потока.
 * @param stream Указатель на поток (файл или stdin)
 * @param result Указатель на структуру для записи результата
 * @return 1 при успехе, 0 при ошибке
 */
int Matrix22Read(FILE* stream, matrix22_t* result);

/**
 * @brief Запись матрицы в поток.
 * @param stream Указатель на поток (файл или stdout)
 * @param m Указатель на матрицу
 */
void Matrix22Write(FILE* stream, const matrix22_t* m);

#endif // MATRIX22_H