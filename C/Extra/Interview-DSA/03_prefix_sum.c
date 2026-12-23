/*
 * Program : Prefix sum: fast range sum
 * Idea    : Store running totals once. Then sum of l..r = prefix[r+1] - prefix[l].
 * Time    : build O(n), each query O(1)
 */

#include <stdio.h>
#define N 6

int main()
{
    int a[N] = {3, 1, 4, 1, 5, 9};
    int prefix[N + 1] = {0};        // prefix[i] = sum of the first i numbers

    for (int i = 0; i < N; i++)
        prefix[i + 1] = prefix[i] + a[i];

    int query[3][2] = {{0, 2}, {1, 4}, {0, 5}};
    printf("Array: 3 1 4 1 5 9\n");
    for (int q = 0; q < 3; q++)
    {
        int l = query[q][0], r = query[q][1];
        printf("Sum of index %d to %d = %d\n", l, r, prefix[r + 1] - prefix[l]);
    }
    return 0;
}

/*
OUTPUT
------
Array: 3 1 4 1 5 9
Sum of index 0 to 2 = 8
Sum of index 1 to 4 = 11
Sum of index 0 to 5 = 23
*/
