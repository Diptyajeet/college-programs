/*
 * Program : Circular linked list
 * Idea    : The last node points back to the first node, so there is no end.
 * Time    : insert O(1) with last pointer
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;
};

class CircularList
{
    Node *last = nullptr;           // last->next is always the first node

public:
    ~CircularList()                 // destructor: frees all nodes at the end
    {
        while (last != nullptr)     // there is no nullptr at the end of a circle,
            delete_first();         // so delete until the list is empty
    }

    void insert_end(int data)
    {
        Node *node = new Node{data, nullptr};
        if (last == nullptr)
            node->next = node;      // one node points to itself
        else
        {
            node->next = last->next;
            last->next = node;
        }
        last = node;
    }

    void delete_first()
    {
        if (last == nullptr)
            return;
        Node *first = last->next;
        if (first == last)
            last = nullptr;         // it was the only node
        else
            last->next = first->next;
        delete first;
    }

    void display()
    {
        if (last == nullptr)
        {
            cout << "List is empty" << endl;
            return;
        }
        Node *p = last->next;
        do                          // do-while: we start and stop at first
        {
            cout << p->data << " -> ";
            p = p->next;
        } while (p != last->next);
        cout << "(back to " << p->data << ")" << endl;
    }
};

int main()
{
    CircularList list;
    list.insert_end(10);
    list.insert_end(20);
    list.insert_end(30);
    list.display();
    cout << "Delete the first node" << endl;
    list.delete_first();
    list.display();
    return 0;
}

/*
OUTPUT
------
10 -> 20 -> 30 -> (back to 10)
Delete the first node
20 -> 30 -> (back to 20)
*/
