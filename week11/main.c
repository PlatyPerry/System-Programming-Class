#include <stdio.h>
#include "math_utils.h"

#ifndef VERSION
#define VERSION "unknown"
#endif

int main(void) {
    printf("my_program version: %s\n", VERSION);
    printf("2 + 3 = %d\n", add(2,3));
    return 0;
}
