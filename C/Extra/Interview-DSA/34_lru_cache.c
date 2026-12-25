/*
 * Program : LRU cache: remove the least recently used item
 * Idea    : A table finds an item fast, and a linked list keeps the order from newest to oldest.
 * Time    : O(1) for get and put
 */

#include <stdio.h>
#include <stdlib.h>
#define KEYS 100                    // keys are from 0 to 99

struct Node
{
    int key, value;
    struct Node *prev, *next;
};

struct Cache
{
    int capacity, size;
    struct Node *where[KEYS];       // key -> node, NULL if it is not in the cache
    struct Node head, tail;         // after head = newest, before tail = oldest
};

// capacity must be 1 or more
void init(struct Cache *c, int capacity)
{
    c->capacity = capacity;
    c->size = 0;
    for (int i = 0; i < KEYS; i++)
        c->where[i] = NULL;
    c->head.next = &c->tail;
    c->tail.prev = &c->head;
}

void unlink_node(struct Node *p)
{
    p->prev->next = p->next;
    p->next->prev = p->prev;
}

void add_front(struct Cache *c, struct Node *p)
{
    p->next = c->head.next;
    p->prev = &c->head;
    p->next->prev = p;
    c->head.next = p;
}

int get(struct Cache *c, int key)
{
    struct Node *p = c->where[key];
    if (p == NULL)
        return -1;
    unlink_node(p);                 // used now, so it becomes the newest
    add_front(c, p);
    return p->value;
}

void remove_oldest(struct Cache *c)
{
    struct Node *p = c->tail.prev;
    unlink_node(p);
    c->where[p->key] = NULL;
    c->size--;
    free(p);
}

void put(struct Cache *c, int key, int value)
{
    if (c->where[key] != NULL)      // already here: change it
    {
        get(c, key);                // makes it the newest
        c->where[key]->value = value;
        return;
    }
    if (c->size == c->capacity)
        remove_oldest(c);
    struct Node *p = malloc(sizeof(struct Node));
    p->key = key;
    p->value = value;
    c->where[key] = p;
    add_front(c, p);
    c->size++;
}

int main()
{
    struct Cache c;
    init(&c, 2);
    put(&c, 1, 10);
    put(&c, 2, 20);
    printf("Get 1: %d\n", get(&c, 1));
    put(&c, 3, 30);                             // full: 2 is the oldest, so it goes out
    printf("After putting 3, get 2: %d\n", get(&c, 2));
    put(&c, 4, 40);                             // now 1 goes out
    printf("After putting 4, get 1: %d\n", get(&c, 1));
    printf("Get 3: %d\n", get(&c, 3));
    printf("Get 4: %d\n", get(&c, 4));
    while (c.size > 0)
        remove_oldest(&c);
    return 0;
}

/*
OUTPUT
------
Get 1: 10
After putting 3, get 2: -1
After putting 4, get 1: -1
Get 3: 30
Get 4: 40
*/
