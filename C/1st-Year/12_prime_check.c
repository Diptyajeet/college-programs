/*
 * Program : Prime number check
 * Idea    : A prime has no divisor from 2 up to its square root.
 * Time    : O(sqrt n)
 */

#include <stdio.h>

int is_prime(int n)
{
    if (n <= 1)
        return 0;                       // 0, 1 and negatives are not prime

    for (int i = 2; i * i <= n; i++)    // i*i <= n means i <= sqrt(n)
        if (n % i == 0)
            return 0;                   // found a divisor, stop here

    return 1;
}

int main()
{
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    if (is_prime(n))
        printf("%d is prime\n", n);
    else
        printf("%d is not prime\n", n);
    return 0;
}

/*
OUTPUT
------
Enter a number: 29
29 is prime
*/
