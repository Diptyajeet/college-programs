/*
 * Program : K-th largest element using a heap
 * Idea    : Keep the k largest numbers in a min heap. The top is the answer.
 * Time    : O(n log k)
 */

#include <functional>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// k must be from 1 to n
int kth_largest(const vector<int> &a, int k)
{
    priority_queue<int, vector<int>, greater<int>> heap;    // min heap with the k largest numbers
    for (int x : a)
    {
        heap.push(x);
        if ((int)heap.size() > k)
            heap.pop();                     // remove the smallest
    }
    return heap.top();
}

int main()
{
    vector<int> a = {3, 2, 1, 5, 6, 4, 5};
    cout << "Array: 3 2 1 5 6 4 5" << endl;
    for (int k = 1; k <= 4; k++)            // the two 5s count as two numbers
        cout << "Largest number " << k << " = " << kth_largest(a, k) << endl;
    // Ready-made: nth_element in <algorithm>
    return 0;
}

/*
OUTPUT
------
Array: 3 2 1 5 6 4 5
Largest number 1 = 6
Largest number 2 = 5
Largest number 3 = 5
Largest number 4 = 4
*/
