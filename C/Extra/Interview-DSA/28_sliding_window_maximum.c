/*
 * Program : Maximum of every window using a deque
 * Idea    : Keep only the numbers that can still be a maximum. They go down, so the front is the biggest.
 * Time    : O(n)
 */

#include <stdio.h>
#include <stdlib.h>

// answer needs n - k + 1 places. Returns how many windows there are
int window_maximum(int a[], int n, int k, int answer[])
{
    if (k < 1 || k > n)
        return 0;
    int *queue = malloc(n * sizeof(int));           // positions, their values go down
    int front = 0, rear = -1, count = 0;
    for (int i = 0; i < n; i++)
    {
        if (front <= rear && queue[front] <= i - k)
            front++;                                // this one left the window
        while (front <= rear && a[queue[rear]] <= a[i])
            rear--;                                 // smaller and older: never useful again
        queue[++rear] = i;
        if (i >= k - 1)
            answer[count++] = a[queue[front]];      // the front is the biggest
    }
    free(queue);
    return count;
}

int main()
{
    int a[] = {1, 3, -1, -3, 5, 3, 6, 7}, answer[8];
    int count = window_maximum(a, 8, 3, answer);
    printf("Array: 1 3 -1 -3 5 3 6 7\n");
    printf("Maximum of every 3:");
    for (int i = 0; i < count; i++)
        printf(" %d", answer[i]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Array: 1 3 -1 -3 5 3 6 7
Maximum of every 3: 3 3 5 5 6 7
*/
