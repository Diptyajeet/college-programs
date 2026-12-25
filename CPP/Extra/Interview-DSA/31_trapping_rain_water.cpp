/*
 * Program : Trapping rain water using two pointers
 * Idea    : Water above a bar = lower one of the highest walls on its two sides - its own height.
 * Time    : O(n), extra space O(1)
 */

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int trap(const vector<int> &height)
{
    int left = 0, right = height.size() - 1, left_max = 0, right_max = 0, water = 0;
    while (left < right)
    {
        if (height[left] < height[right])       // the left side is lower, so it decides
        {
            left_max = max(left_max, height[left]);
            water += left_max - height[left];
            left++;
        }
        else
        {
            right_max = max(right_max, height[right]);
            water += right_max - height[right];
            right--;
        }
    }
    return water;
}

int main()
{
    cout << "Walls 0 1 0 2 1 0 1 3 2 1 2 1: water = " << trap({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}) << endl;
    cout << "Walls 3 0 2 0 4: water = " << trap({3, 0, 2, 0, 4}) << endl;
    return 0;
}

/*
OUTPUT
------
Walls 0 1 0 2 1 0 1 3 2 1 2 1: water = 6
Walls 3 0 2 0 4: water = 7
*/
