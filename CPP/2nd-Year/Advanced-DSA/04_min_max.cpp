/*
 * Program : Minimum and maximum by divide and conquer
 * Idea    : Find min and max of each half, then compare only those answers.
 * Time    : O(n), about 3n/2 comparisons
 */

#include <iostream>
#include <vector>
#include <utility>
using namespace std;

// pair keeps two values together: first = min, second = max
pair<int, int> min_max(const vector<int> &a, int low, int high)
{
    if (low == high)                // one element: it is both min and max
        return {a[low], a[low]};
    if (high == low + 1)            // two elements: one comparison
        return a[low] < a[high] ? make_pair(a[low], a[high])
                                : make_pair(a[high], a[low]);

    int mid = (low + high) / 2;
    pair<int, int> left = min_max(a, low, mid);
    pair<int, int> right = min_max(a, mid + 1, high);
    return {min(left.first, right.first), max(left.second, right.second)};
}

int main()
{
    vector<int> a = {70, 250, 50, 80, 140, 12, 14};
    pair<int, int> answer = min_max(a, 0, a.size() - 1);
    cout << "Minimum = " << answer.first << endl;
    cout << "Maximum = " << answer.second << endl;
    return 0;
}

/*
OUTPUT
------
Minimum = 12
Maximum = 250
*/
