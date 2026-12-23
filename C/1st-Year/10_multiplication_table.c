/*
 * Program : Multiplication table: forward, reverse and sum
 * Idea    : One loop counts up, one counts down, and a running total adds the values.
 * Time    : O(1), always 10 rows
 */

#include <stdio.h>

int main()
{
    int n, sum = 0;
    printf("Enter a number: ");
    scanf("%d", &n);

    printf("Table of %d:\n", n);
    for (int i = 1; i <= 10; i++)       // count up
    {
        printf("%d x %d = %d\n", n, i, n * i);
        sum += n * i;                   // same as sum = sum + n * i
    }

    printf("Reverse:");
    for (int i = 10; i >= 1; i--)       // count down
        printf(" %d", n * i);

    printf("\nSum of the table = %d\n", sum);
    return 0;
}

/*
OUTPUT
------
Enter a number: 7
Table of 7:
7 x 1 = 7
7 x 2 = 14
7 x 3 = 21
7 x 4 = 28
7 x 5 = 35
7 x 6 = 42
7 x 7 = 49
7 x 8 = 56
7 x 9 = 63
7 x 10 = 70
Reverse: 70 63 56 49 42 35 28 21 14 7
Sum of the table = 385
*/
