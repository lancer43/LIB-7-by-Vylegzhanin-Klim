/**
 * @file matrix22.c
 * @brief Реализация библиотеки для работы с матрицами 2x2.
 */
#include "matrix22.h"
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

const matrix22_t MATRIX22_ZERO = { 0, 0, 0, 0 };
const matrix22_t MATRIX22_IDENTITY = { 1, 0, 0, 1 };

matrix22_t Matrix22Create(double a, double b, double c, double d) {
    matrix22_t m = { a, b, c, d };
    return m;
}

void Matrix22SetZero(matrix22_t* m) {
    if (m) {
        *m = MATRIX22_ZERO;
    }
}

void Matrix22SetIdentity(matrix22_t* m) {
    if (m) {
        *m = MATRIX22_IDENTITY;
    }
}

matrix22_t Matrix22Add(const matrix22_t* a, const matrix22_t* b) {
    matrix22_t result;
    if (a && b) {
        result.a = a->a + b->a;
        result.b = a->b + b->b;
        result.c = a->c + b->c;
        result.d = a->d + b->d;
    }
    return result;
}

matrix22_t Matrix22Sub(const matrix22_t* a, const matrix22_t* b) {
    matrix22_t result;
    if (a && b) {
        result.a = a->a - b->a;
        result.b = a->b - b->b;
        result.c = a->c - b->c;
        result.d = a->d - b->d;
    }
    return result;
}

matrix22_t Matrix22Mul(const matrix22_t* a, const matrix22_t* b) {
    matrix22_t result = MATRIX22_ZERO;
    if (a && b) {
        result.a = a->a * b->a + a->b * b->c;
        result.b = a->a * b->b + a->b * b->d;
        result.c = a->c * b->a + a->d * b->c;
        result.d = a->c * b->b + a->d * b->d;
    }
    return result;
}

matrix22_t Matrix22MulDouble(const matrix22_t* m, double scalar) {
    matrix22_t result;
    if (m) {
        result.a = m->a * scalar;
        result.b = m->b * scalar;
        result.c = m->c * scalar;
        result.d = m->d * scalar;
    }
    return result;
}

double Matrix22Determinant(const matrix22_t* m) {
    if (m) {
        return m->a * m->d - m->b * m->c;
    }
    return NAN;
}

double Matrix22Trace(const matrix22_t* m) {
    if (m) {
        return m->a + m->d;
    }
    return NAN;
}

int Matrix22Inverse(const matrix22_t* m, matrix22_t* result) {
    if (!m || !result) return 0;

    double det = Matrix22Determinant(m);
    if (fabs(det) < 1e-12) { // проверка на вырожденность
        return 0;
    }

    double inv_det = 1.0 / det;
    result->a = m->d * inv_det;
    result->b = -m->b * inv_det;
    result->c = -m->c * inv_det;
    result->d = m->a * inv_det;

    return 1;
}

matrix22_t Matrix22Transpose(const matrix22_t* m) {
    matrix22_t result;
    if (m) {
        result.a = m->a;
        result.b = m->c;
        result.c = m->b;
        result.d = m->d;
    }
    return result;
}

double Matrix22Element(const matrix22_t* m, int row, int col) {
    if (!m) return NAN;

    if (row == 0 && col == 0) return m->a;
    if (row == 0 && col == 1) return m->b;
    if (row == 1 && col == 0) return m->c;
    if (row == 1 && col == 1) return m->d;

    return NAN; // индекс вне диапазона
}

int Matrix22Parse(const char* str, matrix22_t* result) {
    if (!str || !result) return 0;

    // пропускаем пробелы в начале
    while (*str == ' ' || *str == '\n' || *str == '\t' || *str == '\r') {
        str++;
    }

    double a, b, c, d;

    // пробуем разные варианты формата
    int n = sscanf(str, "{{%lf,%lf},{%lf,%lf}}", &a, &b, &c, &d);
    if (n != 4)
        n = sscanf(str, "{{%lf , %lf} , {%lf , %lf}}", &a, &b, &c, &d);
    if (n != 4)
        n = sscanf(str, "{{%lf, %lf}, {%lf, %lf}}", &a, &b, &c, &d);
    if (n != 4)
        n = sscanf(str, " { { %lf , %lf } , { %lf , %lf } }", &a, &b, &c, &d);

    if (n == 4) {
        *result = Matrix22Create(a, b, c, d);
        return 1;
    }

    return 0;
}

void Matrix22Format(const matrix22_t* m, char* buffer, size_t size) {
    if (m && buffer && size > 0) {
        snprintf(buffer, size, "{{%g, %g}, {%g, %g}}", m->a, m->b, m->c, m->d);
    }
    else if (buffer && size > 0) {
        buffer[0] = '\0';
    }
}

int Matrix22Read(FILE* stream, matrix22_t* result) {
    if (!stream || !result) return 0;

    char buffer[256];
    if (fgets(buffer, sizeof(buffer), stream)) {
        return Matrix22Parse(buffer, result);
    }
    return 0;
}

void Matrix22Write(FILE* stream, const matrix22_t* m) {
    if (stream && m) {
        fprintf(stream, "{{%g, %g}, {%g, %g}}", m->a, m->b, m->c, m->d);
    }
}