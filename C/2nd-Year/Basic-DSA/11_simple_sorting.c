/*
 * Program : Bubble, selection and insertion sort
 * Idea    : Bubble swaps neighbours, selection picks the smallest, insertion places like playing cards.
 * Time    : O(n^2) each
 */

#include <stdio.h>
#define N 6

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int a[])
{
    for (int i = 0; i < N - 1; i++)
    {
        int swapped = 0;
        for (int j = 0; j < N - 1 - i; j++)
            if (a[j] > a[j + 1])
            {
                swap(&a[j], &a[j + 1]);
                swapped = 1;
            }
        if (!swapped)               // no swap means already sorted
            break;
    }
}

void selection_sort(int a[])
{
    for (int i = 0; i < N - 1; i++)
    {
        int smallest = i;
        for (int j = i + 1; j < N; j++)
            if (a[j] < a[smallest])
                smallest = j;
        swap(&a[i], &a[smallest]);  // put the smallest in front
    }
}

void insertion_sort(int a[])
{
    for (int i = 1; i < N; i++)
    {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];        // shift bigger values right
            j--;
        }
        a[j + 1] = key;
    }
}

void print(const char *name, int a[])
{
    printf("%-11s", name);
    for (int i = 0; i < N; i++)
        printf("%d ", a[i]);
    printf("\n");
}

int main()
{
    int a[N] = {64, 25, 12, 22, 11, 90};
    int b[N] = {64, 25, 12, 22, 11, 90};
    int c[N] = {64, 25, 12, 22, 11, 90};

    print("Original:", a);
    bubble_sort(a);
    print("Bubble:", a);
    selection_sort(b);
    print("Selection:", b);
    insertion_sort(c);
    print("Insertion:", c);
    return 0;
}

/*
OUTPUT
------
Original:  64 25 12 22 11 90
Bubble:    11 12 22 25 64 90
Selection: 11 12 22 25 64 90
Insertion: 11 12 22 25 64 90
*/
