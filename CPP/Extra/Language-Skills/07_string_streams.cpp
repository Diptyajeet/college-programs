/*
 * Program : String streams
 * Idea    : Read words and numbers out of a text line, just like cin reads the keyboard.
 * Time    : O(n)
 */

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

vector<string> split(const string &text, char separator)
{
    vector<string> parts;
    stringstream ss(text);
    string part;
    while (getline(ss, part, separator))    // read until the separator
        parts.push_back(part);
    return parts;
}

int main()
{
    // 1) Take values out of a line
    stringstream line("Amit 21 78.5");
    string name;
    int age;
    double marks;
    line >> name >> age >> marks;           // works just like cin
    cout << name << " is " << age << " and got " << marks << endl;

    // 2) Split by a comma
    for (const string &part : split("C,C++,Python", ','))
        cout << "[" << part << "] ";
    cout << endl;

    // 3) Build a text from different types
    ostringstream out;
    out << "Total: " << 10 + 20 << " items";
    cout << out.str() << endl;

    // 4) Check if a text is a number
    for (string text : {"42", "4x"})
    {
        stringstream ss(text);
        int n;
        char extra;
        bool ok = (ss >> n) && !(ss >> extra);      // nothing may be left
        cout << text << (ok ? " is a number" : " is not a number") << endl;
    }
    return 0;
}

/*
OUTPUT
------
Amit is 21 and got 78.5
[C] [C++] [Python]
Total: 30 items
42 is a number
4x is not a number
*/
