/*
 * Program : Middle and k-th node from the end of a linked list
 * Idea    : Two pointers: one is 2 times faster (middle), or one starts k steps ahead (k-th from the end).
 * Time    : O(n), in one pass
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;
};

Node *middle(Node *head)
{
    Node *slow = head, *fast = head;
    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;              // 1 step
        fast = fast->next->next;        // 2 steps
    }
    return slow;                        // fast is at the end, so slow is in the middle
}

// k = 1 is the last node. Returns nullptr if the list is too short
Node *kth_from_end(Node *head, int k)
{
    Node *first = head, *second = head;
    for (int i = 0; i < k; i++)         // first goes k steps ahead
    {
        if (first == nullptr)
            return nullptr;
        first = first->next;
    }
    while (first != nullptr)            // the gap stays k
    {
        first = first->next;
        second = second->next;
    }
    return second;
}

int main()
{
    Node n[6];
    for (int i = 0; i < 6; i++)         // 10 -> 20 -> 30 -> 40 -> 50 -> 60
    {
        n[i].data = (i + 1) * 10;
        n[i].next = i < 5 ? &n[i + 1] : nullptr;
    }
    cout << "List: 10 20 30 40 50 60" << endl;
    cout << "Middle: " << middle(n)->data << endl;      // 2 middles: we get the second one
    cout << "2nd from the end: " << kth_from_end(n, 2)->data << endl;
    if (kth_from_end(n, 7) == nullptr)
        cout << "7th from the end: not found" << endl;
    return 0;
}

/*
OUTPUT
------
List: 10 20 30 40 50 60
Middle: 40
2nd from the end: 50
7th from the end: not found
*/
