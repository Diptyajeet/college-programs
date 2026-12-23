/*
 * Program : OS: Optimal page replacement
 * Idea    : Remove the page that will not be needed for the longest time. No method can have fewer faults.
 * Time    : O(n^2 x frames)
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    vector<int> pages = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2}, memory;
    const size_t frames = 3;
    int faults = 0;

    cout << "Frames = " << frames << endl;
    for (size_t i = 0; i < pages.size(); i++)
    {
        bool found = find(memory.begin(), memory.end(), pages[i]) != memory.end();
        if (!found)
        {
            faults++;
            if (memory.size() < frames)
                memory.push_back(pages[i]);     // there is still a free frame
            else
            {
                // Where is this page needed next? end() = never again
                auto next_use = [&](int page) {
                    return find(pages.begin() + i + 1, pages.end(), page);
                };
                // the page needed last is the one to remove
                auto victim = max_element(memory.begin(), memory.end(),
                    [&](int a, int b) { return next_use(a) < next_use(b); });
                *victim = pages[i];
            }
        }
        cout << "Page " << pages[i] << ": " << (found ? "hit  " : "fault") << " ";
        for (int page : memory)
            cout << " " << page;
        cout << endl;
    }
    cout << "Optimal page faults = " << faults << endl;
    cout << "(FIFO needs 10 and LRU needs 9 for the same pages)" << endl;
    // A real OS cannot know the future. Optimal is used to judge other methods.
    return 0;
}

/*
OUTPUT
------
Frames = 3
Page 7: fault  7
Page 0: fault  7 0
Page 1: fault  7 0 1
Page 2: fault  2 0 1
Page 0: hit    2 0 1
Page 3: fault  2 0 3
Page 0: hit    2 0 3
Page 4: fault  2 4 3
Page 2: hit    2 4 3
Page 3: hit    2 4 3
Page 0: fault  2 0 3
Page 3: hit    2 0 3
Page 2: hit    2 0 3
Optimal page faults = 7
(FIFO needs 10 and LRU needs 9 for the same pages)
*/
