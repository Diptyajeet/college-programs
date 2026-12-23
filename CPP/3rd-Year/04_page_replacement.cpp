/*
 * Program : OS: FIFO and LRU page replacement
 * Idea    : FIFO removes the oldest page. LRU removes the page not used for the longest time.
 * Time    : O(n x frames)
 */

#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

// Front of the list = next page to remove, back = newest page
int count_faults(const vector<int> &pages, size_t frames, bool use_lru)
{
    list<int> memory;
    int faults = 0;
    for (int page : pages)
    {
        auto place = find(memory.begin(), memory.end(), page);
        if (place != memory.end())      // hit: page is already in memory
        {
            if (use_lru)                // LRU: it was used now, move to the back
            {
                memory.erase(place);
                memory.push_back(page);
            }
            continue;
        }
        faults++;
        if (memory.size() == frames)
            memory.pop_front();         // memory is full: remove one
        memory.push_back(page);
    }
    return faults;
}

int main()
{
    vector<int> pages = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    cout << "Pages:";
    for (int p : pages)
        cout << " " << p;
    cout << "\nFrames = 3" << endl;
    cout << "FIFO page faults = " << count_faults(pages, 3, false) << endl;
    cout << "LRU page faults = " << count_faults(pages, 3, true) << endl;
    return 0;
}

/*
OUTPUT
------
Pages: 7 0 1 2 0 3 0 4 2 3 0 3 2
Frames = 3
FIFO page faults = 10
LRU page faults = 9
*/
