/*
 * Program : Function pointers and qsort
 * Idea    : A function also has an address, so we can pass a function to another function.
 * Time    : qsort average O(n log n)
 */

#include <stdio.h>
#include <stdlib.h>

int add(int a, int b) { return a + b; }
int multiply(int a, int b) { return a * b; }

// "operation" is any function that takes two ints and returns an int
int calculate(int a, int b, int (*operation)(int, int))
{
    return operation(a, b);
}

// qsort needs a compare function:
// negative = a comes first, positive = b comes first, 0 = equal
int ascending(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);               // safer than x - y (no overflow)
}

int descending(const void *a, const void *b)
{
    return ascending(b, a);
}

void print(const char *name, int a[], int n)
{
    printf("%s", name);
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");
}

int main()
{
    printf("4 and 5 with add: %d\n", calculate(4, 5, add));
    printf("4 and 5 with multiply: %d\n", calculate(4, 5, multiply));

    int a[] = {30, 10, 50, 20};
    qsort(a, 4, sizeof(int), ascending);    // qsort is ready-made in C
    print("Ascending: ", a, 4);
    qsort(a, 4, sizeof(int), descending);
    print("Descending:", a, 4);
    return 0;
}

/*
OUTPUT
------
4 and 5 with add: 9
4 and 5 with multiply: 20
Ascending:  10 20 30 50
Descending: 50 30 20 10
*/
