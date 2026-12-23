/*
 * Program : Celsius to Fahrenheit
 * Idea    : F = (9/5 x C) + 32. Be careful: 9/5 must be a decimal division.
 * Time    : O(1)
 */

#include <iostream>
using namespace std;

double c2f(double c)
{
    // 9/5 is 1 for integers (wrong!), 9.0/5.0 is 1.8 (correct)
    return (9.0 / 5.0) * c + 32;
}

int main()
{
    double c;
    cout << "Enter temperature in Celsius: ";
    cin >> c;
    cout << c << " C = " << c2f(c) << " F" << endl;
    return 0;
}

/*
OUTPUT
------
Enter temperature in Celsius: 45
45 C = 113 F
*/
