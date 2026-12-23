/*
 * Program : Circular linked list
 * Idea    : The last node points back to the first node, so there is no end.
 * Time    : insert O(1) with last pointer
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *last = NULL;           // last->next is always the first node

void insert_end(int data)
{
    struct Node *node = malloc(sizeof(struct Node));
    node->data = data;
    if (last == NULL)
        node->next = node;          // one node points to itself
    else
    {
        node->next = last->next;
        last->next = node;
    }
    last = node;
}

void delete_first()
{
    if (last == NULL)
        return;
    struct Node *first = last->next;
    if (first == last)
        last = NULL;                // it was the only node
    else
        last->next = first->next;
    free(first);
}

void display()
{
    if (last == NULL)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *p = last->next;
    do                              // do-while, because we start and stop at first
    {
        printf("%d -> ", p->data);
        p = p->next;
    } while (p != last->next);
    printf("(back to %d)\n", p->data);
}

void free_list()
{
    while (last != NULL)            // there is no NULL at the end of a circle,
        delete_first();             // so delete until the list is empty
}

int main()
{
    insert_end(10);
    insert_end(20);
    insert_end(30);
    display();
    printf("Delete the first node\n");
    delete_first();
    display();
    free_list();                    // give the memory back
    return 0;
}

/*
OUTPUT
------
10 -> 20 -> 30 -> (back to 10)
Delete the first node
20 -> 30 -> (back to 20)
*/
