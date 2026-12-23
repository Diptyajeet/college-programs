/*
 * Program : Hash table with linear probing
 * Idea    : index = key % size. If the slot is taken (collision), try the next slot.
 * Time    : average O(1), worst O(n)
 */

#include <iostream>
#include <vector>
using namespace std;

class HashTable
{
    static const int SIZE = 7;
    enum { EMPTY = -1, DELETED = -2 };  // DELETED: keep searching past it
    vector<int> table;

public:
    HashTable() : table(SIZE, EMPTY) {}

    int search(int key)
    {
        for (int i = 0; i < SIZE; i++)
        {
            int index = (key + i) % SIZE;   // i = how many slots we skipped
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
            return;                         // already there
        for (int i = 0; i < SIZE; i++)
        {
            int index = (key + i) % SIZE;
            if (table[index] < 0)           // EMPTY or DELETED
            {
                table[index] = key;
                cout << "Insert " << key << " at index " << index
                     << " (skipped " << i << ")" << endl;
                return;
            }
        }
        cout << "Table is full" << endl;
    }

    void remove(int key)
    {
        int index = search(key);
        if (index != -1)
            table[index] = DELETED;
    }
};

int main()
{
    HashTable h;
    h.insert(50);                   // 50 % 7 = 1
    h.insert(15);                   // 15 % 7 = 1, collision!
    h.insert(22);                   // 22 % 7 = 1, collision again
    h.insert(12);

    cout << "Search 22: index " << h.search(22) << endl;
    h.remove(15);
    cout << "After deleting 15" << endl;
    cout << "Search 15: index " << h.search(15) << " (-1 = not found)" << endl;
    cout << "Search 22: index " << h.search(22) << endl;
    // Ready-made: #include <unordered_map>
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
