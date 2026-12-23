/*
 * Program : First and last position using binary search
 * Idea    : When the key is found, save it and KEEP searching on the left (first) or right (last).
 * Time    : O(log n)
 */

#include <iostream>
#include <vector>
using namespace std;

int find_position(const vector<int> &a, int key, bool find_first)
{
    int low = 0, high = a.size() - 1, answer = -1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (a[mid] == key)
        {
            answer = mid;           // save it, but do not stop
            if (find_first)
                high = mid - 1;
            else
                low = mid + 1;
        }
        else if (a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return answer;
}

int main()
{
    vector<int> a = {1, 2, 4, 4, 4, 7, 9};
    int key = 4;
    int first = find_position(a, key, true), last = find_position(a, key, false);
    cout << "Array: 1 2 4 4 4 7 9" << endl;
    cout << "First position of " << key << " = " << first << endl;
    cout << "Last position of " << key << " = " << last << endl;
    cout << "Count = " << (first == -1 ? 0 : last - first + 1) << endl;
    // Ready-made: lower_bound and upper_bound in <algorithm>
    return 0;
}

/*
OUTPUT
------
Array: 1 2 4 4 4 7 9
First position of 4 = 2
Last position of 4 = 4
Count = 3
*/
