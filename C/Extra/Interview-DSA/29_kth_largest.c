/*
 * Program : K-th largest element using a heap
 * Idea    : Keep the k largest numbers in a min heap. The top is the answer.
 * Time    : O(n log k)
 */

#include <stdio.h>
#include <stdlib.h>

void swap(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

void sift_down(int heap[], int n, int i)
{
    while (2 * i + 1 < n)
    {
        int child = 2 * i + 1;
        if (child + 1 < n && heap[child + 1] < heap[child])
            child++;                        // the smaller child
        if (heap[i] <= heap[child])
            return;
        swap(&heap[i], &heap[child]);
        i = child;
    }
}

// k must be from 1 to n
int kth_largest(int a[], int n, int k)
{
    int *heap = malloc(k * sizeof(int));    // min heap with the k largest numbers
    for (int i = 0; i < k; i++)
        heap[i] = a[i];
    for (int i = k / 2 - 1; i >= 0; i--)
        sift_down(heap, k, i);

    for (int i = k; i < n; i++)
        if (a[i] > heap[0])                 // bigger than the smallest of them
        {
            heap[0] = a[i];
            sift_down(heap, k, 0);
        }
    int answer = heap[0];
    free(heap);
    return answer;
}

int main()
{
    int a[] = {3, 2, 1, 5, 6, 4, 5};
    printf("Array: 3 2 1 5 6 4 5\n");
    for (int k = 1; k <= 4; k++)            // the two 5s count as two numbers
        printf("Largest number %d = %d\n", k, kth_largest(a, 7, k));
    return 0;
}

/*
OUTPUT
------
Array: 3 2 1 5 6 4 5
Largest number 1 = 6
Largest number 2 = 5
Largest number 3 = 5
Largest number 4 = 4
*/
