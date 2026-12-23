/*
 * Program : Greatest of four numbers
 * Idea    : Assume the first is greatest, then replace it whenever a bigger one is found.
 * Time    : O(1)
 */

#include <stdio.h>

int main()
{
    int a, b, c, d;
    printf("Enter four numbers: ");
    scanf("%d %d %d %d", &a, &b, &c, &d);

    int greatest = a;                   // assume the first is greatest
    if (b > greatest) greatest = b;
    if (c > greatest) greatest = c;
    if (d > greatest) greatest = d;

    printf("Greatest number = %d\n", greatest);
    return 0;
}

/*
OUTPUT
------
Enter four numbers: 12 45 7 30
Greatest number = 45
*/
