/*
 * Program : Stack that also gives the minimum
 * Idea    : With every number, also save the smallest number at that moment.
 * Time    : O(1) for every operation
 */

#include <stdio.h>
#define MAX 100

struct MinStack
{
    int data[MAX], min[MAX];        // min[i] = smallest number from 0 to i
    int top;
};

int push(struct MinStack *s, int x)
{
    if (s->top == MAX - 1)
        return 0;                   // full
    s->top++;
    s->data[s->top] = x;
    if (s->top == 0 || x < s->min[s->top - 1])
        s->min[s->top] = x;
    else
        s->min[s->top] = s->min[s->top - 1];
    return 1;
}

int pop(struct MinStack *s)
{
    if (s->top == -1)
        return 0;                   // empty
    s->top--;                       // the old minimum comes back by itself
    return 1;
}

int main()
{
    struct MinStack s;
    int a[] = {5, 3, 8, 2};
    s.top = -1;
    for (int i = 0; i < 4; i++)
    {
        push(&s, a[i]);
        printf("Push %d: minimum = %d\n", a[i], s.min[s.top]);
    }
    for (int i = 0; i < 3; i++)
    {
        pop(&s);
        printf("Pop: top = %d, minimum = %d\n", s.data[s.top], s.min[s.top]);
    }
    return 0;
}

/*
OUTPUT
------
Push 5: minimum = 5
Push 3: minimum = 3
Push 8: minimum = 3
Push 2: minimum = 2
Pop: top = 8, minimum = 3
Pop: top = 3, minimum = 3
Pop: top = 5, minimum = 5
*/
