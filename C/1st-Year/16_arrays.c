/*
 * Program : Arrays: sum, largest, search and bubble sort
 * Idea    : Visit every element with a loop. Bubble sort swaps neighbours that are in the wrong order.
 * Time    : search O(n), sort O(n^2)
 */

#include <stdio.h>

int main()
{
    int a[] = {42, 7, 19, 88, 3};
    int n = sizeof(a) / sizeof(a[0]);       // number of elements

    // Sum and largest
    int sum = 0, largest = a[0];
    for (int i = 0; i < n; i++)
    {
        sum += a[i];
        if (a[i] > largest)
            largest = a[i];
    }
    printf("Sum = %d, Largest = %d\n", sum, largest);

    // Linear search
    int key = 19;
    for (int i = 0; i < n; i++)
        if (a[i] == key)
            printf("%d found at index %d\n", key, i);

    // Bubble sort: after each round the biggest value reaches the end
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1])
            {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }

    printf("Sorted:");
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Sum = 159, Largest = 88
19 found at index 2
Sorted: 3 7 19 42 88
*/
