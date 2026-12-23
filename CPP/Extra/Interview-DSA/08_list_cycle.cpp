/*
 * Program : Detect a cycle in a linked list (Floyd)
 * Idea    : Slow moves 1 step and fast moves 2 steps. If there is a loop, they must meet.
 * Time    : O(n), extra space O(1)
 */

#include <iostream>
#include <vector>
using namespace std;

struct Node
{
    int data;
    Node *next;
};

// Returns the node where the loop starts, or nullptr
Node *find_cycle(Node *head)
{
    Node *slow = head, *fast = head;
    while (fast && fast->next)
    {
        slow = slow->next;              // 1 step
        fast = fast->next->next;        // 2 steps
        if (slow == fast)
        {
            // from head and from the meeting point, the distance to
            // the start of the loop is the same
            slow = head;
            while (slow != fast)
            {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return nullptr;                     // fast reached the end: no loop
}

int main()
{
    vector<Node> n(5);
    for (int i = 0; i < 5; i++)         // 1 -> 2 -> 3 -> 4 -> 5
        n[i] = {i + 1, i < 4 ? &n[i + 1] : nullptr};
    cout << "Normal list: " << (find_cycle(&n[0]) ? "cycle" : "no cycle") << endl;

    n[4].next = &n[2];                  // 5 points back to 3
    Node *start = find_cycle(&n[0]);
    if (start)
        cout << "After joining 5 to 3: cycle starts at " << start->data << endl;
    return 0;
}

/*
OUTPUT
------
Normal list: no cycle
After joining 5 to 3: cycle starts at 3
*/
