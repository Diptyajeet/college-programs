/*
 * Program : First steps: print, expressions, remainder
 * Idea    : Store values in variables, calculate with them, and use % to test divisibility.
 * Time    : O(1)
 */

#include <iostream>
using namespace std;

int main()
{
    int a = 10, b = 25;
    cout << "The two numbers are: " << a << " and " << b << endl;

    // 3.0 makes the division a decimal division
    cout << "3.0 / 8 - 2 = " << 3.0 / 8 - 2 << endl;

    // * and / are done first, then + and -
    int x = 2, y = 3, z = 3, k = 1;
    cout << "3 * x / y - z + k = " << 3 * x / y - z + k << endl;

    // a++ uses the old value first, ++a increases first
    int n = 4;
    cout << "n++ gives " << n++;
    cout << ", now n is " << n << endl;

    int number;
    cout << "Enter a number: ";
    cin >> number;                  // no & needed, unlike scanf

    if (number % 96 == 0)           // remainder 0 means divisible
        cout << number << " is divisible by 96" << endl;
    else
        cout << number << " is not divisible by 96" << endl;
    return 0;
}

/*
OUTPUT
------
The two numbers are: 10 and 25
3.0 / 8 - 2 = -1.625
3 * x / y - z + k = 0
n++ gives 4, now n is 5
Enter a number: 192
192 is divisible by 96
*/
