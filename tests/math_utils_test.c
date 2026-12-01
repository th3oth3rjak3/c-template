#include "math_utils.h"

#include "utest.h"

#include <limits.h>
#include <stddef.h>

UTEST(math_utils, addition) {
    int result = 0;

    ASSERT_EQ(true, math_add(10, 5, &result));
    ASSERT_EQ(15, result);
}

UTEST(math_utils, subtraction) {
    int result = 0;

    ASSERT_EQ(true, math_subtract(10, 5, &result));
    ASSERT_EQ(5, result);
}

UTEST(math_utils, multiplication) {
    int result = 0;

    ASSERT_EQ(true, math_multiply(10, 5, &result));
    ASSERT_EQ(50, result);
}

UTEST(math_utils, division) {
    int result = 0;

    ASSERT_EQ(true, math_divide(10, 5, &result));
    ASSERT_EQ(2, result);
}

UTEST(math_utils, division_by_zero) {
    int result = 123;

    ASSERT_EQ(false, math_divide(10, 0, &result));
    ASSERT_EQ(123, result);
}

UTEST(math_utils, null_result_pointer) {
    ASSERT_EQ(false, math_add(10, 5, NULL));
    ASSERT_EQ(false, math_subtract(10, 5, NULL));
    ASSERT_EQ(false, math_multiply(10, 5, NULL));
    ASSERT_EQ(false, math_divide(10, 5, NULL));
}

UTEST(math_utils, addition_overflow) {
    int result = 123;

    ASSERT_EQ(false, math_add(INT_MAX, 1, &result));
    ASSERT_EQ(123, result);
}

UTEST(math_utils, subtraction_overflow) {
    int result = 123;

    ASSERT_EQ(false, math_subtract(INT_MIN, 1, &result));
    ASSERT_EQ(123, result);
}

UTEST(math_utils, multiplication_overflow) {
    int result = 123;

    ASSERT_EQ(false, math_multiply(INT_MAX, 2, &result));
    ASSERT_EQ(123, result);
}

UTEST(math_utils, division_overflow) {
    int result = 123;

    ASSERT_EQ(false, math_divide(INT_MIN, -1, &result));
    ASSERT_EQ(123, result);
}

UTEST_MAIN()
