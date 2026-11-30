/* tests/test_sample.c */
#include "sample.h"
#include "utest.h"

UTEST_MAIN()

UTEST(clamp_value, inside_range) {
    EXPECT_EQ(clamp_value(5, 0, 10), 5);
    EXPECT_EQ(clamp_value(-3, -10, 10), -3);
}

UTEST(clamp_value, clamps_below_low) {
    EXPECT_EQ(clamp_value(-5, 0, 10), 0);
    EXPECT_EQ(clamp_value(0, 0, 10), 0);
    EXPECT_EQ(clamp_value(-25, -10, 5), -10);
}

UTEST(clamp_value, clamps_above_high) {
    EXPECT_EQ(clamp_value(15, 0, 10), 10);
    EXPECT_EQ(clamp_value(10, 0, 10), 10);
    EXPECT_EQ(clamp_value(20, -10, 5), 5);
}

UTEST(clamp_value, equal_low_and_high) {
    EXPECT_EQ(clamp_value(0, 4, 4), 4);
    EXPECT_EQ(clamp_value(4, 4, 4), 4);
    EXPECT_EQ(clamp_value(9, 4, 4), 4);
}
