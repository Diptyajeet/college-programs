/*
 * Program : First steps: print, expressions, remainder
 * Idea    : Store values in variables, calculate with them, and use % to test divisibility.
 * Time    : O(1)
 */

#include <stdio.h>

int main()
{
    int a = 10, b = 25;
    printf("The two numbers are: %d and %d\n", a, b);

    // 3.0 makes the division a decimal division
    float result = 3.0 / 8 - 2;
    printf("3.0 / 8 - 2 = %f\n", result);

    // * and / are done first, then + and -
    int x = 2, y = 3, z = 3, k = 1;
    printf("3 * x / y - z + k = %d\n", 3 * x / y - z + k);

    // a++ uses the old value first, ++a increases first
    int n = 4;
    printf("n++ gives %d, ", n++);
    printf("now n is %d\n", n);

    int number;
    printf("Enter a number: ");
    scanf("%d", &number);           // & gives scanf the address of number

    if (number % 96 == 0)           // remainder 0 means divisible
        printf("%d is divisible by 96\n", number);
    else
        printf("%d is not divisible by 96\n", number);
    return 0;
}

/*
OUTPUT
------
The two numbers are: 10 and 25
3.0 / 8 - 2 = -1.625000
3 * x / y - z + k = 0
n++ gives 4, now n is 5
Enter a number: 192
192 is divisible by 96
*/
