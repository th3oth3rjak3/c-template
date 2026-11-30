#include "sample.h"
#include <stdio.h>

// int main(int argc, char **argv)
int main(void) {
    int clamped = clamp_value(42, 0, 100);
    printf("Clamped value: %d\n", clamped);
    return 0;
}
