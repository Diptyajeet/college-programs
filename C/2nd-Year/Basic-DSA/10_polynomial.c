/*
 * Program : Polynomial addition and multiplication
 * Idea    : Index = power, value = coefficient. So {5,0,3} means 5 + 3x^2.
 * Time    : add O(n), multiply O(n*m)
 */

#include <stdio.h>

void print_poly(const char *name, int p[], int n)
{
    int first = 1;
    printf("%s = ", name);
    for (int i = 0; i < n; i++)
    {
        if (p[i] == 0)
            continue;               // skip empty terms
        if (!first)
            printf(" + ");
        if (i == 0)
            printf("%d", p[i]);
        else
            printf("%dx^%d", p[i], i);
        first = 0;
    }
    printf("\n");
}

int main()
{
    int a[3] = {5, 0, 3};           // 5 + 3x^2
    int b[3] = {1, 2, 4};           // 1 + 2x + 4x^2
    int sum[3], product[5] = {0};   // highest power = 2 + 2 = 4

    for (int i = 0; i < 3; i++)
        sum[i] = a[i] + b[i];       // add the same powers

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            product[i + j] += a[i] * b[j];  // x^i * x^j = x^(i+j)

    print_poly("A", a, 3);
    print_poly("B", b, 3);
    print_poly("A + B", sum, 3);
    print_poly("A x B", product, 5);
    return 0;
}

/*
OUTPUT
------
A = 5 + 3x^2
B = 1 + 2x^1 + 4x^2
A + B = 6 + 2x^1 + 7x^2
A x B = 5 + 10x^1 + 23x^2 + 6x^3 + 12x^4
*/
