/*
 * Program : Next greater element using a stack
 * Idea    : The stack keeps numbers still waiting for a bigger one.
 * Time    : O(n)
 */

#include <stdio.h>
#define N 6

int main()
{
    int a[N] = {4, 5, 2, 10, 8, 12}, answer[N];
    int stack[N], top = -1;             // indexes still waiting for an answer

    for (int i = 0; i < N; i++)
    {
        // a[i] is the answer for every smaller number on the stack
        while (top >= 0 && a[stack[top]] < a[i])
            answer[stack[top--]] = a[i];
        stack[++top] = i;
    }
    while (top >= 0)
        answer[stack[top--]] = -1;      // nothing bigger on the right

    for (int i = 0; i < N; i++)
        printf("%d -> %d\n", a[i], answer[i]);
    printf("(-1 means no greater element)\n");
    return 0;
}

/*
OUTPUT
------
4 -> 5
5 -> 10
2 -> 10
10 -> 12
8 -> 12
12 -> -1
(-1 means no greater element)
*/
