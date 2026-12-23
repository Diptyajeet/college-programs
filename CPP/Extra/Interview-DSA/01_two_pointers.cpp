/*
 * Program : Two pointers: pair with a given sum
 * Idea    : In a SORTED array, start from both ends. Sum too small: move left. Too big: move right.
 * Time    : O(n)
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> a = {1, 3, 4, 6, 8, 11};    // must be sorted
    int target = 10, left = 0, right = a.size() - 1;

    cout << "Target = " << target << endl;
    while (left < right)
    {
        int sum = a[left] + a[right];
        if (sum == target)
        {
            cout << "Pair found: " << a[left] << " + " << a[right] << endl;
            return 0;
        }
        if (sum < target)
            left++;                 // need a bigger sum
        else
            right--;                // need a smaller sum
    }
    cout << "No pair found" << endl;
    return 0;
}

/*
OUTPUT
------
Target = 10
Pair found: 4 + 6
*/
