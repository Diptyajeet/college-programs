/*
 * Program : Leap year check
 * Idea    : Leap if divisible by 4 but not by 100, OR divisible by 400.
 * Time    : O(1)
 */

#include <iostream>
using namespace std;

int main()
{
    int year;
    cout << "Enter a year: ";
    cin >> year;

    // && means AND, || means OR
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;

    cout << year << (leap ? " is a leap year" : " is not a leap year") << endl;
    return 0;
}

/*
OUTPUT
------
Enter a year: 2024
2024 is a leap year
*/
