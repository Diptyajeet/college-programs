/*
 * Program : Array insert, delete and traverse
 * Idea    : Insert shifts elements right. Delete shifts elements left.
 * Time    : O(n)
 */

#include <iostream>
#include <vector>
using namespace std;

void display(const vector<int> &a)
{
    for (int x : a)
        cout << x << " ";
    cout << endl;
}

void insert(vector<int> &a, int pos, int value)
{
    a.push_back(0);                             // make one extra place
    for (int i = a.size() - 1; i > pos; i--)    // shift right from the end
        a[i] = a[i - 1];
    a[pos] = value;
}

void delete_at(vector<int> &a, int pos)
{
    for (int i = pos; i + 1 < (int)a.size(); i++)   // shift left
        a[i] = a[i + 1];
    a.pop_back();                               // remove the extra last place
}

int main()
{
    vector<int> a = {10, 20, 30, 40};
    cout << "Start:              ";
    display(a);
    insert(a, 2, 25);
    cout << "Insert 25 at 2:     ";
    display(a);
    delete_at(a, 0);
    cout << "Delete at index 0:  ";
    display(a);
    // Ready-made: a.insert(a.begin() + 2, 25) and a.erase(a.begin())
    return 0;
}

/*
OUTPUT
------
Start:              10 20 30 40
Insert 25 at 2:     10 20 25 30 40
Delete at index 0:  20 25 30 40
*/
