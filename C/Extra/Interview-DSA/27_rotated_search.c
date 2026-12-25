/*
 * Program : Binary search in a rotated sorted array
 * Idea    : One half is always sorted. Check if the key is inside that half, else go to the other half.
 * Time    : O(log n)
 */

#include <stdio.h>

int search_rotated(int a[], int n, int key)
{
    int low = 0, high = n - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (a[mid] == key)
            return mid;
        if (a[low] <= a[mid])                       // the left half is sorted
        {
            if (a[low] <= key && key < a[mid])
                high = mid - 1;                     // the key is inside it
            else
                low = mid + 1;
        }
        else                                        // the right half is sorted
        {
            if (a[mid] < key && key <= a[high])
                low = mid + 1;
            else
                high = mid - 1;
        }
    }
    return -1;
}

int main()
{
    int a[] = {40, 50, 60, 70, 10, 20, 30};         // sorted, then rotated
    printf("Array: 40 50 60 70 10 20 30\n");
    printf("20 is at position %d\n", search_rotated(a, 7, 20));
    printf("40 is at position %d\n", search_rotated(a, 7, 40));
    printf("35 is at position %d\n", search_rotated(a, 7, 35));
    return 0;
}

/*
OUTPUT
------
Array: 40 50 60 70 10 20 30
20 is at position 5
40 is at position 0
35 is at position -1
*/
