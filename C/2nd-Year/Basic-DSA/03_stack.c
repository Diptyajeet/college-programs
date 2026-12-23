/*
 * Program : Stack using an array
 * Idea    : LIFO: Last In, First Out. Like a pile of plates.
 * Time    : push, pop, peek O(1)
 */

#include <stdio.h>
#define MAX 3

int stack[MAX];
int top = -1;                       // -1 means the stack is empty

void push(int value)
{
    if (top == MAX - 1)
    {
        printf("Push %d: Stack Overflow\n", value);
        return;
    }
    stack[++top] = value;           // move top up, then store
    printf("Push %d\n", value);
}

void pop()
{
    if (top == -1)
    {
        printf("Pop: Stack Underflow\n");
        return;
    }
    printf("Pop %d\n", stack[top--]);   // read, then move top down
}

int main()
{
    push(10);
    push(20);
    push(30);
    push(40);                       // no space left
    printf("Top element = %d\n", stack[top]);
    pop();
    pop();
    pop();
    pop();                          // nothing left
    return 0;
}

/*
OUTPUT
------
Push 10
Push 20
Push 30
Push 40: Stack Overflow
Top element = 30
Pop 30
Pop 20
Pop 10
Pop: Stack Underflow
*/
