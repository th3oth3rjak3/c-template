#include "math_utils.h"
#include <stddef.h>

#include <limits.h>

bool math_add(int a, int b, int* result) {
    if (result == NULL) {
        return false;
    }

    if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b)) {
        return false;
    }

    *result = a + b;
    return true;
}

bool math_subtract(int a, int b, int* result) {
    if (result == NULL) {
        return false;
    }

    if ((b < 0 && a > INT_MAX + b) || (b > 0 && a < INT_MIN + b)) {
        return false;
    }

    *result = a - b;
    return true;
}

bool math_multiply(int a, int b, int* result) {
    if (result == NULL) {
        return false;
    }

    if (a > 0) {
        if ((b > 0 && a > INT_MAX / b) || (b < 0 && b < INT_MIN / a)) {
            return false;
        }
    } else if (a < 0) {
        if ((b > 0 && a < INT_MIN / b) || (b < 0 && a < INT_MAX / b)) {
            return false;
        }
    }

    *result = a * b;
    return true;
}

bool math_divide(int a, int b, int* result) {
    if (result == NULL || b == 0) {
        return false;
    }

    if (a == INT_MIN && b == -1) {
        return false;
    }

    *result = a / b;
    return true;
}
