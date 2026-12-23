/*
 * Program : Singly linked list: insert, delete, reverse
 * Idea    : Each node stores data and the link to the next node.
 * Time    : insert at start O(1), others O(n)
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head = NULL;           // empty list

struct Node *new_node(int data)
{
    struct Node *node = malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void insert_start(int data)
{
    struct Node *node = new_node(data);
    node->next = head;
    head = node;
}

void insert_end(int data)
{
    if (head == NULL)
    {
        head = new_node(data);
        return;
    }
    struct Node *p = head;
    while (p->next != NULL)         // walk to the last node
        p = p->next;
    p->next = new_node(data);
}

void delete_value(int data)
{
    struct Node *p = head, *prev = NULL;
    while (p != NULL && p->data != data)
    {
        prev = p;
        p = p->next;
    }
    if (p == NULL)
        return;                     // value is not in the list
    if (prev == NULL)
        head = p->next;             // deleting the first node
    else
        prev->next = p->next;       // jump over the node
    free(p);                        // give the memory back
}

void reverse()
{
    struct Node *prev = NULL, *p = head;
    while (p != NULL)
    {
        struct Node *next = p->next;    // save the rest of the list
        p->next = prev;                 // turn the arrow around
        prev = p;
        p = next;
    }
    head = prev;
}

void display(const char *message)
{
    printf("%-15s", message);
    for (struct Node *p = head; p != NULL; p = p->next)
        printf("%d -> ", p->data);
    printf("NULL\n");
}

void free_list()
{
    while (head != NULL)
    {
        struct Node *next = head->next;     // save it before free
        free(head);
        head = next;
    }
}

int main()
{
    insert_end(20);
    insert_end(30);
    insert_end(40);
    insert_start(10);
    display("After insert:");
    delete_value(30);
    display("Delete 30:");
    reverse();
    display("Reversed:");
    free_list();                    // give the memory back
    return 0;
}

/*
OUTPUT
------
After insert:  10 -> 20 -> 30 -> 40 -> NULL
Delete 30:     10 -> 20 -> 40 -> NULL
Reversed:      40 -> 20 -> 10 -> NULL
*/
