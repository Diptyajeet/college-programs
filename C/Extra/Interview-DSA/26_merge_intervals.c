/*
 * Program : Merge overlapping intervals
 * Idea    : Sort by start. If the next one starts before the last one ends, join them.
 * Time    : O(n log n)
 */

#include <stdio.h>
#include <stdlib.h>

struct Interval
{
    int start, end;
};

int compare(const void *a, const void *b)
{
    const struct Interval *x = a, *y = b;
    return (x->start > y->start) - (x->start < y->start);
}

// Merges inside the array and returns the new count
int merge_intervals(struct Interval a[], int n)
{
    int count = 0;
    qsort(a, n, sizeof(a[0]), compare);             // sort by start
    for (int i = 0; i < n; i++)
    {
        if (count > 0 && a[i].start <= a[count - 1].end)
        {
            if (a[i].end > a[count - 1].end)        // overlap: make the last one longer
                a[count - 1].end = a[i].end;
        }
        else
            a[count++] = a[i];                      // gap: start a new one
    }
    return count;
}

void print_intervals(const char *name, struct Interval a[], int n)
{
    printf("%s:", name);
    for (int i = 0; i < n; i++)
        printf(" [%d,%d]", a[i].start, a[i].end);
    printf("\n");
}

int main()
{
    struct Interval a[] = {{8, 10}, {1, 3}, {2, 6}, {15, 18}, {17, 20}, {4, 5}};
    print_intervals("Intervals", a, 6);
    int n = merge_intervals(a, 6);
    print_intervals("Merged", a, n);
    return 0;
}

/*
OUTPUT
------
Intervals: [8,10] [1,3] [2,6] [15,18] [17,20] [4,5]
Merged: [1,6] [8,10] [15,20]
*/
