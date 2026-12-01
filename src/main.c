#include "math_utils.h"

#include <stdio.h>

int main(void) {
    int result = 0;

    if (math_add(10, 5, &result)) {
        printf("10 + 5 = %d\n", result);
    } else {
        fprintf(stderr, "Addition failed\n");
        return 1;
    }

    if (math_divide(10, 0, &result)) {
        printf("10 / 0 = %d\n", result);
    } else {
        printf("Division by zero was rejected\n");
    }

    return 0;
}
