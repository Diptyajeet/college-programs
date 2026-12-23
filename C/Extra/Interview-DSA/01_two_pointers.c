/*
 * Program : Two pointers: pair with a given sum
 * Idea    : In a SORTED array, start from both ends. Sum too small: move left. Too big: move right.
 * Time    : O(n)
 */

#include <stdio.h>

int main()
{
    int a[] = {1, 3, 4, 6, 8, 11}, n = 6, target = 10;  // must be sorted
    int left = 0, right = n - 1;

    printf("Target = %d\n", target);
    while (left < right)
    {
        int sum = a[left] + a[right];
        if (sum == target)
        {
            printf("Pair found: %d + %d\n", a[left], a[right]);
            return 0;
        }
        if (sum < target)
            left++;                 // need a bigger sum
        else
            right--;                // need a smaller sum
    }
    printf("No pair found\n");
    return 0;
}

/*
OUTPUT
------
Target = 10
Pair found: 4 + 6
*/
