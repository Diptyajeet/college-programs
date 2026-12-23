/*
 * Program : Star patterns
 * Idea    : Outer loop = rows. Inner loops = spaces and stars inside one row.
 * Time    : O(n^2)
 */

#include <iostream>
#include <string>
using namespace std;

// Joins the same text many times: repeat("* ", 3) gives "* * * "
string repeat(string text, int times)
{
    string result;
    for (int i = 0; i < times; i++)
        result += text;
    return result;
}

int main()
{
    int n;
    cout << "Enter number of rows: ";
    cin >> n;

    cout << "\n1) Triangle\n";
    for (int i = 1; i <= n; i++)
        cout << repeat("*", i) << endl;

    cout << "\n2) Odd stars (1, 3, 5...)\n";
    for (int i = 0; i < n; i++)
        cout << repeat("*", 2 * i + 1) << endl;

    cout << "\n3) Right-aligned triangle\n";
    for (int i = 1; i <= n; i++)
        cout << repeat("  ", n - i) << repeat("* ", i) << endl;     // spaces, stars

    cout << "\n4) Pyramid\n";
    for (int i = 1; i <= n; i++)
        cout << repeat(" ", n - i) << repeat("* ", i) << endl;

    cout << "\n5) Upside-down pyramid\n";
    for (int i = n; i >= 1; i--)
        cout << repeat(" ", n - i) << repeat("* ", i) << endl;

    cout << "\n6) Upside-down right-aligned triangle\n";
    for (int i = n; i >= 1; i--)
        cout << repeat("  ", n - i) << repeat("* ", i) << endl;
    return 0;
}

/*
OUTPUT
------
Enter number of rows: 4

1) Triangle
*
**
***
****

2) Odd stars (1, 3, 5...)
*
***
*****
*******

3) Right-aligned triangle
      *
    * *
  * * *
* * * *

4) Pyramid
   *
  * *
 * * *
* * * *

5) Upside-down pyramid
* * * *
 * * *
  * *
   *

6) Upside-down right-aligned triangle
* * * *
  * * *
    * *
      *
*/
