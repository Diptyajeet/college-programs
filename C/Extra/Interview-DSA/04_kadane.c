/*
 * Program : Maximum subarray sum (Kadane)
 * Idea    : At each number: continue the old sum, or start fresh from here? Take the bigger one.
 * Time    : O(n)
 */

#include <stdio.h>

int main()
{
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4}, n = 9;
    int current = a[0], best = a[0];
    int start = 0, best_start = 0, best_end = 0;

    for (int i = 1; i < n; i++)
    {
        if (current < 0)            // a negative sum only hurts: start fresh
        {
            current = a[i];
            start = i;
        }
        else
            current += a[i];

        if (current > best)
        {
            best = current;
            best_start = start;
            best_end = i;
        }
    }
    printf("Maximum sum = %d\nSubarray:", best);
    for (int i = best_start; i <= best_end; i++)
        printf(" %d", a[i]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Maximum sum = 6
Subarray: 4 -1 2 1
*/
