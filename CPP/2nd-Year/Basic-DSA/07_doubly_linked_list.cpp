/*
 * Program : Doubly linked list
 * Idea    : Each node knows both its next AND its previous node, so we can walk both ways.
 * Time    : insert at end O(1) with tail
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *prev, *next;
};

class DoublyList
{
    Node *head = nullptr, *tail = nullptr;

public:
    ~DoublyList()                   // destructor: frees all nodes at the end
    {
        while (head != nullptr)
        {
            Node *next = head->next;    // save it before delete
            delete head;
            head = next;
        }
    }

    void insert_end(int data)
    {
        Node *node = new Node{data, tail, nullptr}; // old last node is before it
        if (tail == nullptr)
            head = node;            // first node of the list
        else
            tail->next = node;
        tail = node;
    }

    void delete_value(int data)
    {
        Node *p = head;
        while (p != nullptr && p->data != data)
            p = p->next;
        if (p == nullptr)
            return;

        if (p->prev) p->prev->next = p->next;   // join the left side
        else         head = p->next;
        if (p->next) p->next->prev = p->prev;   // join the right side
        else         tail = p->prev;
        delete p;
    }

    void display()
    {
        cout << "Forward: ";
        for (Node *p = head; p != nullptr; p = p->next)
            cout << " " << p->data;
        cout << "\nBackward:";
        for (Node *p = tail; p != nullptr; p = p->prev)
            cout << " " << p->data;
        cout << endl;
    }
};

int main()
{
    DoublyList list;
    list.insert_end(10);
    list.insert_end(20);
    list.insert_end(30);
    list.display();
    cout << "Delete 20" << endl;
    list.delete_value(20);
    list.display();
    return 0;
}

/*
OUTPUT
------
Forward:  10 20 30
Backward: 30 20 10
Delete 20
Forward:  10 30
Backward: 30 10
*/
