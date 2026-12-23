/*
 * Program : Bit manipulation
 * Idea    : Every number is stored as bits. &, OR, ^ and shifts work on those bits directly.
 * Time    : O(number of bits)
 */

#include <stdio.h>

void print_bits(const char *name, unsigned int n)
{
    printf("%-14s", name);
    for (int i = 7; i >= 0; i--)
        printf("%u", (n >> i) & 1);         // take one bit at a time
    printf(" = %u\n", n);
}

int main()
{
    unsigned int a = 12, b = 10;
    print_bits("a", a);
    print_bits("b", b);
    print_bits("a & b", a & b);             // 1 only if both are 1
    print_bits("a | b", a | b);             // 1 if any is 1
    print_bits("a ^ b", a ^ b);             // 1 if they are different
    print_bits("a << 1", a << 1);           // same as a x 2
    print_bits("a >> 1", a >> 1);           // same as a / 2

    unsigned int n = 5;
    print_bits("n", n);
    print_bits("set bit 1", n | (1u << 1));
    print_bits("clear bit 0", n & ~(1u << 0));
    print_bits("flip bit 2", n ^ (1u << 2));

    printf("7 is %s\n", (7 & 1) ? "odd" : "even");      // last bit 1 = odd
    // a power of 2 has only one 1-bit
    printf("Is 16 a power of 2? %s\n", (16 & (16 - 1)) == 0 ? "Yes" : "No");

    int ones = 0;
    for (unsigned int x = 29; x > 0; x = x & (x - 1))   // removes the last 1-bit
        ones++;
    printf("29 has %d one-bits\n", ones);

    // XOR trick: equal numbers cancel, the single one remains
    int list[] = {4, 7, 4, 9, 7}, single = 0;
    for (int i = 0; i < 5; i++)
        single ^= list[i];
    printf("Number without a pair = %d\n", single);
    return 0;
}

/*
OUTPUT
------
a             00001100 = 12
b             00001010 = 10
a & b         00001000 = 8
a | b         00001110 = 14
a ^ b         00000110 = 6
a << 1        00011000 = 24
a >> 1        00000110 = 6
n             00000101 = 5
set bit 1     00000111 = 7
clear bit 0   00000100 = 4
flip bit 2    00000001 = 1
7 is odd
Is 16 a power of 2? Yes
29 has 4 one-bits
Number without a pair = 9
*/
