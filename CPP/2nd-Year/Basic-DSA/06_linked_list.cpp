/*
 * Program : Singly linked list: insert, delete, reverse
 * Idea    : Each node stores data and the link to the next node.
 * Time    : insert at start O(1), others O(n)
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;
    Node(int d) : data(d), next(nullptr) {}     // nullptr = points to nothing
};

class LinkedList
{
    Node *head = nullptr;

public:
    ~LinkedList()                   // destructor: frees all nodes at the end
    {
        while (head != nullptr)
        {
            Node *next = head->next;    // save it before delete
            delete head;
            head = next;
        }
    }

    void insert_start(int data)
    {
        Node *node = new Node(data);
        node->next = head;
        head = node;
    }

    void insert_end(int data)
    {
        if (head == nullptr)
        {
            head = new Node(data);
            return;
        }
        Node *p = head;
        while (p->next != nullptr)  // walk to the last node
            p = p->next;
        p->next = new Node(data);
    }

    void delete_value(int data)
    {
        Node *p = head, *prev = nullptr;
        while (p != nullptr && p->data != data)
        {
            prev = p;
            p = p->next;
        }
        if (p == nullptr)
            return;                 // value is not in the list
        if (prev == nullptr)
            head = p->next;         // deleting the first node
        else
            prev->next = p->next;   // jump over the node
        delete p;                   // give the memory back
    }

    void reverse()
    {
        Node *prev = nullptr, *p = head;
        while (p != nullptr)
        {
            Node *next = p->next;   // save the rest of the list
            p->next = prev;         // turn the arrow around
            prev = p;
            p = next;
        }
        head = prev;
    }

    void display()
    {
        for (Node *p = head; p != nullptr; p = p->next)
            cout << p->data << " -> ";
        cout << "NULL" << endl;
    }
};

int main()
{
    LinkedList list;
    list.insert_end(20);
    list.insert_end(30);
    list.insert_end(40);
    list.insert_start(10);
    cout << "After insert:  ";
    list.display();
    list.delete_value(30);
    cout << "Delete 30:     ";
    list.display();
    list.reverse();
    cout << "Reversed:      ";
    list.display();
    return 0;
}

/*
OUTPUT
------
After insert:  10 -> 20 -> 30 -> 40 -> NULL
Delete 30:     10 -> 20 -> 40 -> NULL
Reversed:      40 -> 20 -> 10 -> NULL
*/
