/*
 * Program : Dynamic memory: malloc, realloc, free
 * Idea    : Ask for memory while the program is running, grow it when needed, and always give it back.
 * Time    : append O(1) on average
 */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int capacity = 2, count = 0;
    int *a = malloc(capacity * sizeof(int));    // space for 2 numbers
    if (a == NULL)                              // always check malloc
        return 1;

    for (int i = 1; i <= 5; i++)
    {
        if (count == capacity)                  // full: make it double
        {
            // use a temp pointer, so "a" is not lost if realloc fails
            int *bigger = realloc(a, 2 * capacity * sizeof(int));
            if (bigger == NULL)
            {
                free(a);
                return 1;
            }
            a = bigger;
            capacity *= 2;
            printf("Array is full, new capacity = %d\n", capacity);
        }
        a[count++] = i * 10;
    }

    printf("Values:");
    for (int i = 0; i < count; i++)
        printf(" %d", a[i]);
    printf("\n");

    free(a);                    // give the memory back
    a = NULL;                   // so nobody uses the old address by mistake

    int *zeros = calloc(3, sizeof(int));        // calloc also fills with 0
    if (zeros == NULL)
        return 1;
    printf("calloc gives: %d %d %d\n", zeros[0], zeros[1], zeros[2]);
    free(zeros);
    return 0;
}

/*
OUTPUT
------
Array is full, new capacity = 4
Array is full, new capacity = 8
Values: 10 20 30 40 50
calloc gives: 0 0 0
*/
