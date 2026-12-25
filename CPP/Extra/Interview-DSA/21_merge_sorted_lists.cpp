/*
 * Program : Merge two sorted linked lists
 * Idea    : Compare the two first nodes, and join the smaller one to the answer.
 * Time    : O(n + m)
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Node
{
    int data;
    Node *next;
};

Node *make_list(const vector<int> &a)
{
    Node *head = nullptr;
    for (int i = a.size() - 1; i >= 0; i--)     // insert at the front, from last to first
        head = new Node{a[i], head};
    return head;
}

Node *merge_lists(Node *a, Node *b)
{
    Node dummy{0, nullptr}, *tail = &dummy;     // dummy saves us from a special first step
    while (a != nullptr && b != nullptr)
    {
        if (a->data <= b->data)
        {
            tail->next = a;
            a = a->next;
        }
        else
        {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = a != nullptr ? a : b;          // join what is left
    return dummy.next;
}

void display(const string &name, Node *p)
{
    cout << name << ":";
    for (; p != nullptr; p = p->next)
        cout << " " << p->data;
    cout << endl;
}

void free_list(Node *p)
{
    while (p != nullptr)
    {
        Node *next = p->next;
        delete p;
        p = next;
    }
}

int main()
{
    Node *a = make_list({1, 4, 6}), *b = make_list({2, 3, 6, 9});
    display("List A", a);
    display("List B", b);
    a = merge_lists(a, b);                      // uses the same nodes, no new memory
    display("Merged", a);
    free_list(a);
    return 0;
}

/*
OUTPUT
------
List A: 1 4 6
List B: 2 3 6 9
Merged: 1 2 3 4 6 6 9
*/
