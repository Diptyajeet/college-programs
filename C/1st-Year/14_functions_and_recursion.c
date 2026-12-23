/*
 * Program : Functions and recursion
 * Idea    : A function is a reusable block. A recursive function calls itself until it reaches a base case.
 * Time    : sum O(n), fibonacci O(2^n)
 */

#include <stdio.h>

float average(int a, int b, int c)
{
    return (a + b + c) / 3.0;
}

// Force of gravity: F = m x g
float force(float mass)
{
    return mass * 9.8;
}

// 1 + 2 + ... + n  =  (sum up to n-1) + n
int sum_natural(int n)
{
    if (n <= 0)                 // base case: stops the recursion
        return 0;
    return sum_natural(n - 1) + n;
}

// Series: 0 1 1 2 3 5 8 ...  each term = sum of the previous two
int fibonacci(int n)
{
    if (n <= 1)
        return 0;               // 1st term
    if (n == 2)
        return 1;               // 2nd term
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{
    int n;
    printf("Enter n: ");
    scanf("%d", &n);

    printf("Average of 4, 8, 9 = %.2f\n", average(4, 8, 9));
    printf("Force on 10 kg = %.2f N\n", force(10));
    printf("Sum of first %d numbers = %d\n", n, sum_natural(n));
    printf("Fibonacci series:");
    for (int i = 1; i <= n; i++)
        printf(" %d", fibonacci(i));
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Enter n: 7
Average of 4, 8, 9 = 7.00
Force on 10 kg = 98.00 N
Sum of first 7 numbers = 28
Fibonacci series: 0 1 1 2 3 5 8
*/
