/*
 * Program : Circular queue using an array
 * Idea    : FIFO: First In, First Out. After the last index we go back to 0 using %.
 * Time    : enqueue, dequeue O(1)
 */

#include <iostream>
using namespace std;

class CircularQueue
{
    static const int MAX = 4;
    int data[MAX];
    int front, count;               // count = how many elements are inside

public:
    CircularQueue() : front(0), count(0) {}

    void enqueue(int value)
    {
        if (count == MAX)
        {
            cout << "Enqueue " << value << ": Queue is full" << endl;
            return;
        }
        int rear = (front + count) % MAX;   // % brings the index back to 0
        data[rear] = value;
        count++;
        cout << "Enqueue " << value << " at index " << rear << endl;
    }

    void dequeue()
    {
        if (count == 0)
        {
            cout << "Dequeue: Queue is empty" << endl;
            return;
        }
        cout << "Dequeue " << data[front] << endl;
        front = (front + 1) % MAX;
        count--;
    }

    void display()
    {
        cout << "Queue:";
        for (int i = 0; i < count; i++)
            cout << " " << data[(front + i) % MAX];
        cout << endl;
    }
};

int main()
{
    CircularQueue q;
    for (int i = 1; i <= 5; i++)
        q.enqueue(i * 10);          // the 5th one does not fit
    q.dequeue();
    q.dequeue();
    q.enqueue(50);                  // goes to index 0: that is "circular"
    q.display();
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
