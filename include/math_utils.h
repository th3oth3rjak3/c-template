#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <stdbool.h>

/*
 * Arithmetic operations return true on success.
 *
 * They return false if:
 * - result is NULL
 * - The operation would overflow
 *
 * On failure, *result is left unchanged.
 */

bool math_add(int a, int b, int* result);
bool math_subtract(int a, int b, int* result);
bool math_multiply(int a, int b, int* result);
bool math_divide(int a, int b, int* result);

#endif // MATH_UTILS_H
