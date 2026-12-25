/*
 * Program : Merge two sorted linked lists
 * Idea    : Compare the two first nodes, and join the smaller one to the answer.
 * Time    : O(n + m)
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *make_list(int a[], int n)
{
    struct Node *head = NULL;
    for (int i = n - 1; i >= 0; i--)        // insert at the front, from last to first
    {
        struct Node *p = malloc(sizeof(struct Node));
        p->data = a[i];
        p->next = head;
        head = p;
    }
    return head;
}

struct Node *merge(struct Node *a, struct Node *b)
{
    struct Node dummy, *tail = &dummy;      // dummy saves us from a special first step
    while (a != NULL && b != NULL)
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
    tail->next = a != NULL ? a : b;         // join what is left
    return dummy.next;
}

void display(const char *name, struct Node *p)
{
    printf("%s:", name);
    for (; p != NULL; p = p->next)
        printf(" %d", p->data);
    printf("\n");
}

void free_list(struct Node *p)
{
    while (p != NULL)
    {
        struct Node *next = p->next;
        free(p);
        p = next;
    }
}

int main()
{
    int x[] = {1, 4, 6}, y[] = {2, 3, 6, 9};
    struct Node *a = make_list(x, 3), *b = make_list(y, 4);
    display("List A", a);
    display("List B", b);
    a = merge(a, b);                        // uses the same nodes, no new memory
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
