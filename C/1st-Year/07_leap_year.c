/*
 * Program : Leap year check
 * Idea    : Leap if divisible by 4 but not by 100, OR divisible by 400.
 * Time    : O(1)
 */

#include <stdio.h>

int main()
{
    int year;
    printf("Enter a year: ");
    scanf("%d", &year);

    // && means AND, || means OR
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        printf("%d is a leap year\n", year);
    else
        printf("%d is not a leap year\n", year);
    return 0;
}

/*
OUTPUT
------
Enter a year: 2024
2024 is a leap year
*/
