/*
 * Program : Heap sort
 * Idea    : Build a max heap (parent bigger than children), then move the root to the end again and again.
 * Time    : O(n log n)
 */

#include <iostream>
#include <vector>
using namespace std;

// Push a[i] down until it is bigger than its children
void heapify(vector<int> &a, int n, int i)
{
    int largest = i;
    int left = 2 * i + 1, right = 2 * i + 2;    // children in the array

    if (left < n && a[left] > a[largest])   largest = left;
    if (right < n && a[right] > a[largest]) largest = right;

    if (largest != i)
    {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

void heap_sort(vector<int> &a)
{
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--)        // build the max heap
        heapify(a, n, i);
    for (int end = n - 1; end > 0; end--)
    {
        swap(a[0], a[end]);                     // biggest value goes to the end
        heapify(a, end, 0);                     // fix the smaller heap
    }
}

int main()
{
    vector<int> a = {12, 11, 13, 5, 6, 7};
    heap_sort(a);
    cout << "Sorted:";
    for (int x : a)
        cout << " " << x;
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Sorted: 5 6 7 11 12 13
*/
