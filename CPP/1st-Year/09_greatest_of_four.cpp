/*
 * Program : Greatest of four numbers
 * Idea    : Assume the first is greatest, then replace it whenever a bigger one is found.
 * Time    : O(1)
 */

#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
    int a, b, c, d;
    cout << "Enter four numbers: ";
    cin >> a >> b >> c >> d;

    // Our own logic
    int greatest = a;               // assume the first is greatest
    if (b > greatest) greatest = b;
    if (c > greatest) greatest = c;
    if (d > greatest) greatest = d;
    cout << "Greatest number = " << greatest << endl;

    // C++ also has a ready-made max()
    cout << "Using max() = " << max({a, b, c, d}) << endl;
    return 0;
}

/*
OUTPUT
------
Enter four numbers: 12 45 7 30
Greatest number = 45
Using max() = 45
*/
