/*
 * Program : Minimum and maximum by divide and conquer
 * Idea    : Find min and max of each half, then compare only those answers.
 * Time    : O(n), about 3n/2 comparisons
 */

#include <stdio.h>

struct Pair
{
    int min, max;
};

struct Pair min_max(int a[], int low, int high)
{
    struct Pair result, left, right;

    if (low == high)                // one element: it is both min and max
    {
        result.min = result.max = a[low];
        return result;
    }
    if (high == low + 1)            // two elements: one comparison
    {
        result.min = a[low] < a[high] ? a[low] : a[high];
        result.max = a[low] < a[high] ? a[high] : a[low];
        return result;
    }

    int mid = (low + high) / 2;
    left = min_max(a, low, mid);
    right = min_max(a, mid + 1, high);

    result.min = left.min < right.min ? left.min : right.min;
    result.max = left.max > right.max ? left.max : right.max;
    return result;
}

int main()
{
    int a[] = {70, 250, 50, 80, 140, 12, 14};
    struct Pair answer = min_max(a, 0, 6);
    printf("Minimum = %d\nMaximum = %d\n", answer.min, answer.max);
    return 0;
}

/*
OUTPUT
------
Minimum = 12
Maximum = 250
*/
