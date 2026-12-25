/*
 * Program : Two sum using a hash table
 * Idea    : For every number, look for its partner (target - number) in a hash table of the numbers before it.
 * Time    : O(n) on average
 */

#include <stdio.h>
#include <stdlib.h>

// Finds i and j with a[i] + a[j] = target. Returns 1 if they exist
int two_sum(int a[], int n, int target, int *i, int *j)
{
    int size = 2 * n + 1, found = 0;            // bigger than n, so there is always an empty place
    int *table = malloc(size * sizeof(int));    // hash table of positions, -1 = empty
    for (int k = 0; k < size; k++)
        table[k] = -1;

    for (int k = 0; k < n && !found; k++)
    {
        int need = target - a[k];
        int h = (unsigned)need % size;
        while (table[h] != -1 && a[table[h]] != need)
            h = (h + 1) % size;                 // linear probing
        if (table[h] != -1)                     // we saw the partner before
        {
            *i = table[h];
            *j = k;
            found = 1;
        }
        h = (unsigned)a[k] % size;              // remember this number
        while (table[h] != -1)
            h = (h + 1) % size;
        table[h] = k;
    }
    free(table);
    return found;
}

int main()
{
    int a[] = {8, 3, 11, 5, 2}, i, j;
    printf("Array: 8 3 11 5 2\n");
    if (two_sum(a, 5, 7, &i, &j))
        printf("Target 7: positions %d and %d\n", i, j);
    if (two_sum(a, 5, 16, &i, &j))
        printf("Target 16: positions %d and %d\n", i, j);
    if (!two_sum(a, 5, 6, &i, &j))              // 3 + 3 uses the same number twice
        printf("Target 6: no pair\n");
    return 0;
}

/*
OUTPUT
------
Array: 8 3 11 5 2
Target 7: positions 3 and 4
Target 16: positions 2 and 3
Target 6: no pair
*/
