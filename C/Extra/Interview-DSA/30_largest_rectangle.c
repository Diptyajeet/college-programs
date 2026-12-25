/*
 * Program : Largest rectangle in a histogram using a stack
 * Idea    : A bar can grow until a shorter bar on each side. A stack of rising bars finds both sides.
 * Time    : O(n)
 */

#include <stdio.h>
#include <stdlib.h>

int largest_rectangle(int height[], int n)
{
    int *stack = malloc((n + 1) * sizeof(int));     // positions, their heights go up
    int top = -1, best = 0;
    for (int i = 0; i <= n; i++)
    {
        int now = i < n ? height[i] : 0;            // height 0 at the end empties the stack
        while (top >= 0 && height[stack[top]] >= now)
        {
            int h = height[stack[top--]];           // this bar cannot go further right
            int left = top >= 0 ? stack[top] : -1;  // the first shorter bar on the left
            int area = h * (i - left - 1);
            if (area > best)
                best = area;
        }
        stack[++top] = i;
    }
    free(stack);
    return best;
}

int main()
{
    int a[] = {2, 1, 5, 6, 2, 3}, b[] = {2, 2, 2};
    printf("Bars 2 1 5 6 2 3: area = %d\n", largest_rectangle(a, 6));      // 5 and 6, width 2
    printf("Bars 2 2 2: area = %d\n", largest_rectangle(b, 3));
    return 0;
}

/*
OUTPUT
------
Bars 2 1 5 6 2 3: area = 10
Bars 2 2 2: area = 6
*/
