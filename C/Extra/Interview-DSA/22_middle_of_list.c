/*
 * Program : Middle and k-th node from the end of a linked list
 * Idea    : Two pointers: one is 2 times faster (middle), or one starts k steps ahead (k-th from the end).
 * Time    : O(n), in one pass
 */

#include <stdio.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *middle(struct Node *head)
{
    struct Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;              // 1 step
        fast = fast->next->next;        // 2 steps
    }
    return slow;                        // fast is at the end, so slow is in the middle
}

// k = 1 is the last node. Returns NULL if the list is too short
struct Node *kth_from_end(struct Node *head, int k)
{
    struct Node *first = head, *second = head;
    for (int i = 0; i < k; i++)         // first goes k steps ahead
    {
        if (first == NULL)
            return NULL;
        first = first->next;
    }
    while (first != NULL)               // the gap stays k
    {
        first = first->next;
        second = second->next;
    }
    return second;
}

int main()
{
    struct Node n[6];
    for (int i = 0; i < 6; i++)         // 10 -> 20 -> 30 -> 40 -> 50 -> 60
    {
        n[i].data = (i + 1) * 10;
        n[i].next = i < 5 ? &n[i + 1] : NULL;
    }
    printf("List: 10 20 30 40 50 60\n");
    printf("Middle: %d\n", middle(n)->data);        // 2 middles: we get the second one
    printf("2nd from the end: %d\n", kth_from_end(n, 2)->data);
    if (kth_from_end(n, 7) == NULL)
        printf("7th from the end: not found\n");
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
