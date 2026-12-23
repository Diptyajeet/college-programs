/*
 * Program : Arrays: sum, largest, search and bubble sort
 * Idea    : Visit every element with a loop. Bubble sort swaps neighbours that are in the wrong order.
 * Time    : search O(n), sort O(n^2)
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> a = {42, 7, 19, 88, 3};     // vector = array that can grow
    int n = a.size();

    // Sum and largest
    int sum = 0, largest = a[0];
    for (int x : a)                         // x takes each value one by one
    {
        sum += x;
        if (x > largest)
            largest = x;
    }
    cout << "Sum = " << sum << ", Largest = " << largest << endl;

    // Linear search
    int key = 19;
    for (int i = 0; i < n; i++)
        if (a[i] == key)
            cout << key << " found at index " << i << endl;

    // Bubble sort: after each round the biggest value reaches the end
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1])
                swap(a[j], a[j + 1]);

    cout << "Sorted:";
    for (int x : a)
        cout << " " << x;
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Sum = 159, Largest = 88
19 found at index 2
Sorted: 3 7 19 42 88
*/
