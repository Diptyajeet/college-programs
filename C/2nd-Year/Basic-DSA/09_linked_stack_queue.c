/*
 * Program : Stack and queue using linked lists
 * Idea    : Stack: add and remove at the front. Queue: add at the rear, remove from the front.
 * Time    : O(1) each
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *top = NULL;                    // for the stack
struct Node *front = NULL, *rear = NULL;    // for the queue

struct Node *new_node(int data, struct Node *next)
{
    struct Node *node = malloc(sizeof(struct Node));
    node->data = data;
    node->next = next;
    return node;
}

void push(int data)
{
    top = new_node(data, top);      // the new node becomes the top
}

void enqueue(int data)
{
    struct Node *node = new_node(data, NULL);
    if (rear == NULL)
        front = node;
    else
        rear->next = node;
    rear = node;
}

// Removes the first node. Used by both pop and dequeue.
// Call it only when the list is not empty.
int remove_first(struct Node **first)
{
    struct Node *node = *first;
    int data = node->data;
    *first = node->next;
    free(node);
    return data;
}

int main()
{
    for (int i = 1; i <= 3; i++)
    {
        push(i);
        enqueue(i);
    }
    printf("Added 1, 2, 3 to both\n");

    printf("Stack (last in, first out): ");
    while (top != NULL)
        printf("%d ", remove_first(&top));

    printf("\nQueue (first in, first out): ");
    while (front != NULL)
        printf("%d ", remove_first(&front));
    rear = NULL;                    // the queue is empty now
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Added 1, 2, 3 to both
Stack (last in, first out): 3 2 1
Queue (first in, first out): 1 2 3
*/
