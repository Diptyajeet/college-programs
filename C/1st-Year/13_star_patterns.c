/*
 * Program : Star patterns
 * Idea    : Outer loop = rows. Inner loops = spaces and stars inside one row.
 * Time    : O(n^2)
 */

#include <stdio.h>

// Prints the same text many times, so the patterns stay short
void repeat(const char *text, int times)
{
    for (int i = 0; i < times; i++)
        printf("%s", text);
}

int main()
{
    int n;
    printf("Enter number of rows: ");
    scanf("%d", &n);

    printf("\n1) Triangle\n");
    for (int i = 1; i <= n; i++)
    {
        repeat("*", i);
        printf("\n");
    }

    printf("\n2) Odd stars (1, 3, 5...)\n");
    for (int i = 0; i < n; i++)
    {
        repeat("*", 2 * i + 1);
        printf("\n");
    }

    printf("\n3) Right-aligned triangle\n");
    for (int i = 1; i <= n; i++)
    {
        repeat("  ", n - i);            // spaces first
        repeat("* ", i);                // then stars
        printf("\n");
    }

    printf("\n4) Pyramid\n");
    for (int i = 1; i <= n; i++)
    {
        repeat(" ", n - i);
        repeat("* ", i);
        printf("\n");
    }

    printf("\n5) Upside-down pyramid\n");
    for (int i = n; i >= 1; i--)
    {
        repeat(" ", n - i);
        repeat("* ", i);
        printf("\n");
    }

    printf("\n6) Upside-down right-aligned triangle\n");
    for (int i = n; i >= 1; i--)
    {
        repeat("  ", n - i);
        repeat("* ", i);
        printf("\n");
    }
    return 0;
}

/*
OUTPUT
------
Enter number of rows: 4

1) Triangle
*
**
***
****

2) Odd stars (1, 3, 5...)
*
***
*****
*******

3) Right-aligned triangle
      *
    * *
  * * *
* * * *

4) Pyramid
   *
  * *
 * * *
* * * *

5) Upside-down pyramid
* * * *
 * * *
  * *
   *

6) Upside-down right-aligned triangle
* * * *
  * * *
    * *
      *
*/
