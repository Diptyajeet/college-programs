/*
 * Program : Longest increasing subsequence using binary search
 * Idea    : For every length, keep the smallest last number. Binary search finds where a new number goes.
 * Time    : O(n log n)
 */

#include <stdio.h>
#include <stdlib.h>

int longest_increasing(int a[], int n)
{
    int *tail = malloc((n + 1) * sizeof(int));  // tail[i] = smallest end of a sequence of length i + 1
    int length = 0;
    for (int i = 0; i < n; i++)
    {
        int low = 0, high = length;             // tail is sorted, so use binary search
        while (low < high)
        {
            int mid = (low + high) / 2;
            if (tail[mid] < a[i])
                low = mid + 1;
            else
                high = mid;
        }
        tail[low] = a[i];                       // a smaller end is easier to continue
        if (low == length)
            length++;                           // it goes after all the ends: longer sequence
    }
    free(tail);
    return length;
}

int main()
{
    int a[] = {10, 9, 2, 5, 3, 7, 101, 18}, b[] = {4, 4, 4};
    printf("10 9 2 5 3 7 101 18: length = %d\n", longest_increasing(a, 8));    // 2 3 7 18
    printf("4 4 4: length = %d\n", longest_increasing(b, 3));                  // equal is not increasing
    return 0;
}

/*
OUTPUT
------
10 9 2 5 3 7 101 18: length = 4
4 4 4: length = 1
*/
