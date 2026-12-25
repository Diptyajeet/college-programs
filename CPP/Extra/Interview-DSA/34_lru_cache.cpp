/*
 * Program : LRU cache: remove the least recently used item
 * Idea    : A table finds an item fast, and a linked list keeps the order from newest to oldest.
 * Time    : O(1) for get and put
 */

#include <iostream>
#include <list>
#include <unordered_map>
#include <utility>
using namespace std;

class LRUCache
{
    int capacity;
    list<pair<int, int>> items;                                     // key and value, front = newest
    unordered_map<int, list<pair<int, int>>::iterator> where;       // key -> place in the list

public:
    LRUCache(int c) : capacity(c) {}                    // capacity must be 1 or more

    int get(int key)
    {
        auto it = where.find(key);
        if (it == where.end())
            return -1;
        items.splice(items.begin(), items, it->second);     // used now, so move it to the front
        return it->second->second;
    }

    void put(int key, int value)
    {
        if (where.count(key))                   // already here: change it
        {
            get(key);                           // makes it the newest
            items.front().second = value;
            return;
        }
        if ((int)items.size() == capacity)
        {
            where.erase(items.back().first);    // remove the oldest
            items.pop_back();
        }
        items.push_front({key, value});
        where[key] = items.begin();
    }
};

int main()
{
    LRUCache c(2);
    c.put(1, 10);
    c.put(2, 20);
    cout << "Get 1: " << c.get(1) << endl;
    c.put(3, 30);                               // full: 2 is the oldest, so it goes out
    cout << "After putting 3, get 2: " << c.get(2) << endl;
    c.put(4, 40);                               // now 1 goes out
    cout << "After putting 4, get 1: " << c.get(1) << endl;
    cout << "Get 3: " << c.get(3) << endl;
    cout << "Get 4: " << c.get(4) << endl;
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
