/*
 * Program : STL algorithms and lambda functions
 * Idea    : sort, find_if, count_if, accumulate... A lambda is a small function without a name.
 * Time    : sort O(n log n), others O(n)
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

void print(const char *name, const vector<int> &v)
{
    cout << name;
    for (int x : v)
        cout << " " << x;
    cout << endl;
}

int main()
{
    vector<int> v = {5, 2, 8, 2, 9, 4};

    sort(v.begin(), v.end());
    print("Sorted:", v);
    // lambda: [outside variables](parameters) { body }
    sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
    print("Descending:", v);

    int limit = 4;                  // [limit] lets the lambda use it
    cout << "Bigger than 4: "
         << count_if(v.begin(), v.end(), [limit](int x) { return x > limit; }) << endl;
    cout << "Sum: " << accumulate(v.begin(), v.end(), 0) << endl;
    cout << "Largest: " << *max_element(v.begin(), v.end()) << endl;   // * reads it

    auto it = find(v.begin(), v.end(), 8);
    if (it != v.end())              // end() means not found
        cout << "8 is at index " << it - v.begin() << endl;

    transform(v.begin(), v.end(), v.begin(), [](int x) { return x * 10; });
    print("Times 10:", v);

    // unique moves duplicates to the end, erase removes them
    v.erase(unique(v.begin(), v.end()), v.end());
    print("No duplicates:", v);
    return 0;
}

/*
OUTPUT
------
Sorted: 2 2 4 5 8 9
Descending: 9 8 5 4 2 2
Bigger than 4: 3
Sum: 30
Largest: 9
8 is at index 1
Times 10: 90 80 50 40 20 20
No duplicates: 90 80 50 40 20
*/
