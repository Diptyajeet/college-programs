/*
 * Program : Merge sort
 * Idea    : Divide into halves, sort each half, then merge the two sorted halves.
 * Time    : O(n log n) always
 */

#include <iostream>
#include <vector>
using namespace std;

// Merge two sorted parts: low..mid and mid+1..high
void merge(vector<int> &a, int low, int mid, int high)
{
    vector<int> temp;
    int i = low, j = mid + 1;

    while (i <= mid && j <= high)       // take the smaller front value
        temp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
    while (i <= mid)                    // copy what is left
        temp.push_back(a[i++]);
    while (j <= high)
        temp.push_back(a[j++]);

    for (size_t k = 0; k < temp.size(); k++)
        a[low + k] = temp[k];
}

void merge_sort(vector<int> &a, int low, int high)
{
    if (low >= high)                    // one element is already sorted
        return;
    int mid = (low + high) / 2;
    merge_sort(a, low, mid);
    merge_sort(a, mid + 1, high);
    merge(a, low, mid, high);
}

int main()
{
    vector<int> a = {38, 27, 43, 3, 9, 82, 10};
    merge_sort(a, 0, a.size() - 1);
    cout << "Sorted:";
    for (int x : a)
        cout << " " << x;
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Sorted: 3 9 10 27 38 43 82
*/
