/*
 * Program : Doubly linked list
 * Idea    : Each node knows both its next AND its previous node, so we can walk both ways.
 * Time    : insert at end O(1) with tail
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *prev, *next;
};

struct Node *head = NULL, *tail = NULL;

void insert_end(int data)
{
    struct Node *node = malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    node->prev = tail;              // the old last node is before it
    if (tail == NULL)
        head = node;                // first node of the list
    else
        tail->next = node;
    tail = node;
}

void delete_value(int data)
{
    struct Node *p = head;
    while (p != NULL && p->data != data)
        p = p->next;
    if (p == NULL)
        return;

    if (p->prev) p->prev->next = p->next;   // join the left side
    else         head = p->next;
    if (p->next) p->next->prev = p->prev;   // join the right side
    else         tail = p->prev;
    free(p);
}

void display()
{
    printf("Forward: ");
    for (struct Node *p = head; p != NULL; p = p->next)
        printf(" %d", p->data);
    printf("\nBackward:");
    for (struct Node *p = tail; p != NULL; p = p->prev)
        printf(" %d", p->data);
    printf("\n");
}

void free_list()
{
    while (head != NULL)
    {
        struct Node *next = head->next;     // save it before free
        free(head);
        head = next;
    }
    tail = NULL;
}

int main()
{
    insert_end(10);
    insert_end(20);
    insert_end(30);
    display();
    printf("Delete 20\n");
    delete_value(20);
    display();
    free_list();                    // give the memory back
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
