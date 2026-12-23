/*
 * Program : Multiplication table: forward, reverse and sum
 * Idea    : One loop counts up, one counts down, and a running total adds the values.
 * Time    : O(1), always 10 rows
 */

#include <iostream>
using namespace std;

int main()
{
    int n, sum = 0;
    cout << "Enter a number: ";
    cin >> n;

    cout << "Table of " << n << ":" << endl;
    for (int i = 1; i <= 10; i++)       // count up
    {
        cout << n << " x " << i << " = " << n * i << endl;
        sum += n * i;                   // same as sum = sum + n * i
    }

    cout << "Reverse:";
    for (int i = 10; i >= 1; i--)       // count down
        cout << " " << n * i;

    cout << "\nSum of the table = " << sum << endl;
    return 0;
}

/*
OUTPUT
------
Enter a number: 7
Table of 7:
7 x 1 = 7
7 x 2 = 14
7 x 3 = 21
7 x 4 = 28
7 x 5 = 35
7 x 6 = 42
7 x 7 = 49
7 x 8 = 56
7 x 9 = 63
7 x 10 = 70
Reverse: 70 63 56 49 42 35 28 21 14 7
Sum of the table = 385
*/
