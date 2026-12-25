/*
 * Program : Two sum using a hash table
 * Idea    : For every number, look for its partner (target - number) in a hash table of the numbers before it.
 * Time    : O(n) on average
 */

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

// Finds i and j with a[i] + a[j] = target
bool two_sum(const vector<int> &a, int target, int &i, int &j)
{
    unordered_map<int, int> position;           // number -> where we saw it
    for (int k = 0; k < (int)a.size(); k++)
    {
        auto partner = position.find(target - a[k]);
        if (partner != position.end())          // we saw the partner before
        {
            i = partner->second;
            j = k;
            return true;
        }
        position[a[k]] = k;                     // remember this number
    }
    return false;
}

int main()
{
    vector<int> a = {8, 3, 11, 5, 2};
    int i, j;
    cout << "Array: 8 3 11 5 2" << endl;
    if (two_sum(a, 7, i, j))
        cout << "Target 7: positions " << i << " and " << j << endl;
    if (two_sum(a, 16, i, j))
        cout << "Target 16: positions " << i << " and " << j << endl;
    if (!two_sum(a, 6, i, j))                   // 3 + 3 uses the same number twice
        cout << "Target 6: no pair" << endl;
    return 0;
}

/*
OUTPUT
------
Array: 8 3 11 5 2
Target 7: positions 3 and 4
Target 16: positions 2 and 3
Target 6: no pair
*/
