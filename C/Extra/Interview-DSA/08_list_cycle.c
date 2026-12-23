/*
 * Program : Detect a cycle in a linked list (Floyd)
 * Idea    : Slow moves 1 step and fast moves 2 steps. If there is a loop, they must meet.
 * Time    : O(n), extra space O(1)
 */

#include <stdio.h>

struct Node
{
    int data;
    struct Node *next;
};

// Returns the node where the loop starts, or NULL
struct Node *find_cycle(struct Node *head)
{
    struct Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL)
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
    return NULL;                        // fast reached the end: no loop
}

int main()
{
    struct Node n[5];
    for (int i = 0; i < 5; i++)         // 1 -> 2 -> 3 -> 4 -> 5
    {
        n[i].data = i + 1;
        n[i].next = i < 4 ? &n[i + 1] : NULL;
    }
    printf("Normal list: %s\n", find_cycle(n) ? "cycle" : "no cycle");

    n[4].next = &n[2];                  // 5 points back to 3
    struct Node *start = find_cycle(n);
    if (start != NULL)
        printf("After joining 5 to 3: cycle starts at %d\n", start->data);
    return 0;
}

/*
OUTPUT
------
Normal list: no cycle
After joining 5 to 3: cycle starts at 3
*/
