/*
 * Program : Trapping rain water using two pointers
 * Idea    : Water above a bar = lower one of the highest walls on its two sides - its own height.
 * Time    : O(n), extra space O(1)
 */

#include <stdio.h>

int trap(int height[], int n)
{
    int left = 0, right = n - 1, left_max = 0, right_max = 0, water = 0;
    while (left < right)
    {
        if (height[left] < height[right])       // the left side is lower, so it decides
        {
            if (height[left] > left_max)
                left_max = height[left];
            water += left_max - height[left];
            left++;
        }
        else
        {
            if (height[right] > right_max)
                right_max = height[right];
            water += right_max - height[right];
            right--;
        }
    }
    return water;
}

int main()
{
    int a[] = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, b[] = {3, 0, 2, 0, 4};
    printf("Walls 0 1 0 2 1 0 1 3 2 1 2 1: water = %d\n", trap(a, 12));
    printf("Walls 3 0 2 0 4: water = %d\n", trap(b, 5));
    return 0;
}

/*
OUTPUT
------
Walls 0 1 0 2 1 0 1 3 2 1 2 1: water = 6
Walls 3 0 2 0 4: water = 7
*/
