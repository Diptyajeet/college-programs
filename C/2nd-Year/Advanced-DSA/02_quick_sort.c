/*
 * Program : Quick sort
 * Idea    : Put the pivot in its correct place, smaller to the left, bigger to the right. Repeat on both sides.
 * Time    : average O(n log n), worst O(n^2)
 */

#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Puts the last element (pivot) in its correct place, returns that place
int partition(int a[], int low, int high)
{
    int pivot = a[high], i = low;   // i = next place for a smaller value
    for (int j = low; j < high; j++)
        if (a[j] < pivot)
            swap(&a[i++], &a[j]);
    swap(&a[i], &a[high]);
    return i;
}

void quick_sort(int a[], int low, int high)
{
    if (low >= high)
        return;
    int p = partition(a, low, high);
    quick_sort(a, low, p - 1);      // left of the pivot
    quick_sort(a, p + 1, high);     // right of the pivot
}

int main()
{
    int a[] = {10, 80, 30, 90, 40, 50, 70}, n = 7;
    quick_sort(a, 0, n - 1);
    printf("Sorted:");
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Sorted: 10 30 40 50 70 80 90
*/
