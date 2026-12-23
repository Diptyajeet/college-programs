/*
 * Program : Uppercase, lowercase or neither
 * Idea    : Characters are stored as numbers (ASCII): A-Z is 65-90 and a-z is 97-122.
 * Time    : O(1)
 */

#include <iostream>
using namespace std;

int main()
{
    char ch;
    cout << "Enter a character: ";
    cin >> ch;

    cout << "ASCII value = " << int(ch) << endl;    // int() shows the number

    if (ch >= 'a' && ch <= 'z')
        cout << ch << " is lowercase" << endl;
    else if (ch >= 'A' && ch <= 'Z')
        cout << ch << " is uppercase" << endl;
    else
        cout << ch << " is not an alphabet" << endl;
    return 0;
}

/*
OUTPUT
------
Enter a character: g
ASCII value = 103
g is lowercase
*/
