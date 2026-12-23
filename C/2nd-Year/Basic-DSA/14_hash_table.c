/*
 * Program : Hash table with linear probing
 * Idea    : index = key % size. If the slot is taken (collision), try the next slot.
 * Time    : average O(1), worst O(n)
 */

#include <stdio.h>
#define SIZE 7
#define EMPTY -1
#define DELETED -2                  // was used before, so keep searching past it

int table[SIZE];

int search(int key)
{
    for (int i = 0; i < SIZE; i++)
    {
        int index = (key % SIZE + i) % SIZE;    // i = how many slots we skipped
        if (table[index] == key)
            return index;
        if (table[index] == EMPTY)
            return -1;
    }
    return -1;
}

void insert(int key)
{
    if (search(key) != -1)
        return;                     // already there
    for (int i = 0; i < SIZE; i++)
    {
        int index = (key % SIZE + i) % SIZE;
        if (table[index] < 0)       // EMPTY or DELETED
        {
            table[index] = key;
            printf("Insert %d at index %d (skipped %d)\n", key, index, i);
            return;
        }
    }
    printf("Table is full\n");
}

void delete_key(int key)
{
    int index = search(key);
    if (index != -1)
        table[index] = DELETED;
}

int main()
{
    for (int i = 0; i < SIZE; i++)
        table[i] = EMPTY;

    insert(50);                     // 50 % 7 = 1
    insert(15);                     // 15 % 7 = 1, collision!
    insert(22);                     // 22 % 7 = 1, collision again
    insert(12);

    printf("Search 22: index %d\n", search(22));
    delete_key(15);
    printf("After deleting 15\n");
    printf("Search 15: index %d (-1 = not found)\n", search(15));
    printf("Search 22: index %d\n", search(22));
    return 0;
}

/*
OUTPUT
------
Insert 50 at index 1 (skipped 0)
Insert 15 at index 2 (skipped 1)
Insert 22 at index 3 (skipped 2)
Insert 12 at index 5 (skipped 0)
Search 22: index 3
After deleting 15
Search 15: index -1 (-1 = not found)
Search 22: index 3
*/
