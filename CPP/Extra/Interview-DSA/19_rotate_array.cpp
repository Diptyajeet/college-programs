/*
 * Program : Rotate an array to the right by k
 * Idea    : Reverse all, then reverse the first k, then reverse the rest.
 * Time    : O(n), extra space O(1)
 */

#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

void reverse_part(vector<int> &a, int low, int high)
{
    while (low < high)
        swap(a[low++], a[high--]);
}

void rotate_right(vector<int> &a, int k)
{
    int n = a.size();
    if (n == 0)
        return;
    k = k % n;                      // n turns give the same array again
    reverse_part(a, 0, n - 1);      // 7 6 5 4 3 2 1
    reverse_part(a, 0, k - 1);      // 5 6 7 4 3 2 1
    reverse_part(a, k, n - 1);      // 5 6 7 1 2 3 4
}

void print_array(const string &name, const vector<int> &a)
{
    cout << name << ":";
    for (int x : a)
        cout << " " << x;
    cout << endl;
}

int main()
{
    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    print_array("Array", a);
    rotate_right(a, 3);
    print_array("Rotated right by 3", a);
    rotate_right(a, 11);            // same as 4, so we get the first array back
    print_array("Rotated right by 11", a);
    // Ready-made: rotate in <algorithm>
    return 0;
}

/*
OUTPUT
------
Array: 1 2 3 4 5 6 7
Rotated right by 3: 5 6 7 1 2 3 4
Rotated right by 11: 1 2 3 4 5 6 7
*/
