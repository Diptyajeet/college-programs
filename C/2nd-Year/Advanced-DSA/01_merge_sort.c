/*
 * Program : Merge sort
 * Idea    : Divide into halves, sort each half, then merge the two sorted halves.
 * Time    : O(n log n) always
 */

#include <stdio.h>

// Merge two sorted parts: low..mid and mid+1..high
void merge(int a[], int low, int mid, int high)
{
    int temp[50], i = low, j = mid + 1, k = 0;

    while (i <= mid && j <= high)               // take the smaller front value
        temp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid)                            // copy what is left
        temp[k++] = a[i++];
    while (j <= high)
        temp[k++] = a[j++];

    for (i = 0; i < k; i++)
        a[low + i] = temp[i];
}

void merge_sort(int a[], int low, int high)
{
    if (low >= high)                // one element is already sorted
        return;
    int mid = (low + high) / 2;
    merge_sort(a, low, mid);
    merge_sort(a, mid + 1, high);
    merge(a, low, mid, high);
}

int main()
{
    int a[] = {38, 27, 43, 3, 9, 82, 10}, n = 7;
    merge_sort(a, 0, n - 1);
    printf("Sorted:");
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Sorted: 3 9 10 27 38 43 82
*/
