/*
 * Program : Circular queue using an array
 * Idea    : FIFO: First In, First Out. After the last index we go back to 0 using %.
 * Time    : enqueue, dequeue O(1)
 */

#include <stdio.h>
#define MAX 4

int queue[MAX];
int front = 0, count = 0;           // count = how many elements are inside

void enqueue(int value)
{
    if (count == MAX)
    {
        printf("Enqueue %d: Queue is full\n", value);
        return;
    }
    int rear = (front + count) % MAX;   // % brings the index back to 0
    queue[rear] = value;
    count++;
    printf("Enqueue %d at index %d\n", value, rear);
}

void dequeue()
{
    if (count == 0)
    {
        printf("Dequeue: Queue is empty\n");
        return;
    }
    printf("Dequeue %d\n", queue[front]);
    front = (front + 1) % MAX;
    count--;
}

int main()
{
    for (int i = 1; i <= 5; i++)
        enqueue(i * 10);            // the 5th one does not fit
    dequeue();
    dequeue();
    enqueue(50);                    // goes to index 0: that is "circular"

    printf("Queue:");
    for (int i = 0; i < count; i++)
        printf(" %d", queue[(front + i) % MAX]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Enqueue 10 at index 0
Enqueue 20 at index 1
Enqueue 30 at index 2
Enqueue 40 at index 3
Enqueue 50: Queue is full
Dequeue 10
Dequeue 20
Enqueue 50 at index 0
Queue: 30 40 50
*/
