#include <stdio.h>

int main()
{
    char number = 140;
    printf("%d\n", number);

    number = 130;
    printf("%d\n", number);
    // assume 4 byte integers
    int x = 2147483647; // the maximum value of a 4-byte signed integer
    printf("%d\n", x);

    x = x + 1; // integer overflow, undefined behavior
    printf("%d\n", x);

    return 0;
}