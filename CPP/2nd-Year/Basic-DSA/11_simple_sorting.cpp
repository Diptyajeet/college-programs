/*
 * Program : Bubble, selection and insertion sort
 * Idea    : Bubble swaps neighbours, selection picks the smallest, insertion places like playing cards.
 * Time    : O(n^2) each
 */

#include <iostream>
#include <vector>
using namespace std;

// The vector is passed as a copy, so the original stays unsorted
vector<int> bubble_sort(vector<int> a)
{
    int n = a.size();
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        if (!swapped)               // no swap means already sorted
            break;
    }
    return a;
}

vector<int> selection_sort(vector<int> a)
{
    int n = a.size();
    for (int i = 0; i < n - 1; i++)
    {
        int smallest = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[smallest])
                smallest = j;
        swap(a[i], a[smallest]);    // put the smallest in front
    }
    return a;
}

vector<int> insertion_sort(vector<int> a)
{
    for (int i = 1; i < (int)a.size(); i++)
    {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];        // shift bigger values right
            j--;
        }
        a[j + 1] = key;
    }
    return a;
}

void print(string name, const vector<int> &a)
{
    cout << name;
    for (int x : a)
        cout << x << " ";
    cout << endl;
}

int main()
{
    vector<int> a = {64, 25, 12, 22, 11, 90};
    print("Original:  ", a);
    print("Bubble:    ", bubble_sort(a));
    print("Selection: ", selection_sort(a));
    print("Insertion: ", insertion_sort(a));
    return 0;
}

/*
OUTPUT
------
Original:  64 25 12 22 11 90
Bubble:    11 12 22 25 64 90
Selection: 11 12 22 25 64 90
Insertion: 11 12 22 25 64 90
*/
