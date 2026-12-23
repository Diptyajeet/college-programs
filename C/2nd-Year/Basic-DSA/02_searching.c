/*
 * Program : Linear search and binary search
 * Idea    : Linear checks one by one. Binary needs a SORTED array and removes half each time.
 * Time    : linear O(n), binary O(log n)
 */

#include <stdio.h>

// Both functions return the index, or -1 if the key is not found
int linear_search(int a[], int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key)
            return i;
    return -1;
}

int binary_search(int a[], int n, int key)
{
    int low = 0, high = n - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (a[mid] == key)
            return mid;
        if (a[mid] < key)
            low = mid + 1;          // key is in the right half
        else
            high = mid - 1;         // key is in the left half
    }
    return -1;
}

int main()
{
    int a[] = {2, 5, 8, 12, 16, 23, 38, 56};    // already sorted
    int n = sizeof(a) / sizeof(a[0]), key;

    printf("Array: 2 5 8 12 16 23 38 56\n");
    printf("Enter number to search: ");
    scanf("%d", &key);

    printf("Linear search: index %d\n", linear_search(a, n, key));
    printf("Binary search: index %d\n", binary_search(a, n, key));
    printf("(-1 means not found)\n");
    return 0;
}

/*
OUTPUT
------
Array: 2 5 8 12 16 23 38 56
Enter number to search: 23
Linear search: index 5
Binary search: index 5
(-1 means not found)
*/
