/*
 * Program : Linear search and binary search
 * Idea    : Linear checks one by one. Binary needs a SORTED array and removes half each time.
 * Time    : linear O(n), binary O(log n)
 */

#include <iostream>
#include <vector>
using namespace std;

// Both functions return the index, or -1 if the key is not found
int linear_search(const vector<int> &a, int key)
{
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] == key)
            return i;
    return -1;
}

int binary_search(const vector<int> &a, int key)
{
    int low = 0, high = a.size() - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (a[mid] == key)
            return mid;
        if (a[mid] < key)
            low = mid + 1;          // key is in the right half
        else
            high = mid - 1;         // key is in the left half
    }
    return -1;
}

int main()
{
    vector<int> a = {2, 5, 8, 12, 16, 23, 38, 56};  // already sorted
    int key;
    cout << "Array: 2 5 8 12 16 23 38 56" << endl;
    cout << "Enter number to search: ";
    cin >> key;

    cout << "Linear search: index " << linear_search(a, key) << endl;
    cout << "Binary search: index " << binary_search(a, key) << endl;
    cout << "(-1 means not found)" << endl;
    return 0;
}

/*
OUTPUT
------
Array: 2 5 8 12 16 23 38 56
Enter number to search: 23
Linear search: index 5
Binary search: index 5
(-1 means not found)
*/
