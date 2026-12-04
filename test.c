#include <stdio.h>

int main()
{
    // Integer formats
    int a = 123;
    int b = 0123;
    int c = 0x1A;

    // Floating-point formats
    float x = 12.45;
    float y = 2.5e3;

    // Operators
    a += 10;
    a /= 2;
    a %= 3;
    a <<= 1;
    a >>= 1;

    // Logical and bitwise operators
    if (a != b && a >= c)
    {
        a = a | b;
        a = a ^ c;
    }

    // Ternary and symbols
    int max = (a > b) ? a : b;

    // Escape sequences
    char ch1 = '\n';
    char ch2 = '\t';
    char ch3 = '\\';

    char str[] = "Hello\nWorld";

    return 0;
}