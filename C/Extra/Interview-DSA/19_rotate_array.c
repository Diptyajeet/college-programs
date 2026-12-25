/*
 * Program : Rotate an array to the right by k
 * Idea    : Reverse all, then reverse the first k, then reverse the rest.
 * Time    : O(n), extra space O(1)
 */

#include <stdio.h>

void reverse(int a[], int low, int high)
{
    while (low < high)
    {
        int t = a[low];
        a[low++] = a[high];
        a[high--] = t;
    }
}

void rotate_right(int a[], int n, int k)
{
    if (n == 0)
        return;
    k = k % n;                      // n turns give the same array again
    reverse(a, 0, n - 1);           // 7 6 5 4 3 2 1
    reverse(a, 0, k - 1);           // 5 6 7 4 3 2 1
    reverse(a, k, n - 1);           // 5 6 7 1 2 3 4
}

void print_array(const char *name, int a[], int n)
{
    printf("%s:", name);
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");
}

int main()
{
    int a[] = {1, 2, 3, 4, 5, 6, 7};
    print_array("Array", a, 7);
    rotate_right(a, 7, 3);
    print_array("Rotated right by 3", a, 7);
    rotate_right(a, 7, 11);         // same as 4, so we get the first array back
    print_array("Rotated right by 11", a, 7);
    return 0;
}

/*
OUTPUT
------
Array: 1 2 3 4 5 6 7
Rotated right by 3: 5 6 7 1 2 3 4
Rotated right by 11: 1 2 3 4 5 6 7
*/
