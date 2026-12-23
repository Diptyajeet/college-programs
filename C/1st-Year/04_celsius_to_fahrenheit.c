/*
 * Program : Celsius to Fahrenheit
 * Idea    : F = (9/5 x C) + 32. Be careful: 9/5 must be a decimal division.
 * Time    : O(1)
 */

#include <stdio.h>

// Takes Celsius, gives back Fahrenheit
float c2f(float c)
{
    // 9/5 is 1 for integers (wrong!), 9.0/5.0 is 1.8 (correct)
    return (9.0 / 5.0) * c + 32;
}

int main()
{
    float c;
    printf("Enter temperature in Celsius: ");
    scanf("%f", &c);
    printf("%.2f C = %.2f F\n", c, c2f(c));   // %.2f = 2 digits after the point
    return 0;
}

/*
OUTPUT
------
Enter temperature in Celsius: 45
45.00 C = 113.00 F
*/
