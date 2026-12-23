/*
 * Program : Prefix sum: fast range sum
 * Idea    : Store running totals once. Then sum of l..r = prefix[r+1] - prefix[l].
 * Time    : build O(n), each query O(1)
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> a = {3, 1, 4, 1, 5, 9};
    vector<int> prefix = {0};       // prefix[i] = sum of the first i numbers
    for (int x : a)
        prefix.push_back(prefix.back() + x);

    vector<pair<int, int>> queries = {{0, 2}, {1, 4}, {0, 5}};
    cout << "Array: 3 1 4 1 5 9" << endl;
    for (auto &q : queries)
        cout << "Sum of index " << q.first << " to " << q.second << " = "
             << prefix[q.second + 1] - prefix[q.first] << endl;
    return 0;
}

/*
OUTPUT
------
Array: 3 1 4 1 5 9
Sum of index 0 to 2 = 8
Sum of index 1 to 4 = 11
Sum of index 0 to 5 = 23
*/
