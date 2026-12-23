/*
 * Program : Write to a file and read it back
 * Idea    : Open -> write -> close, then open -> read -> close.
 * Time    : O(n)
 */

#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
using namespace std;

int main()
{
    ofstream out("notes.txt");          // ofstream = write (creates the file)
    if (!out)
    {
        cout << "Could not open the file" << endl;
        return 1;
    }
    out << "Hello MAKAUT" << endl;
    out << "C++ file handling is easy" << endl;
    out.close();

    out.open("notes.txt", ios::app);    // app = append (add at the end)
    out << "This line was added later" << endl;
    out.close();

    ifstream in("notes.txt");           // ifstream = read
    string line;
    int count = 0;
    while (getline(in, line))           // stops at the end of the file
    {
        count++;
        cout << count << ": " << line << endl;
    }
    in.close();
    cout << "Total lines = " << count << endl;

    remove("notes.txt");                // delete the practice file
    return 0;
}

/*
OUTPUT
------
1: Hello MAKAUT
2: C++ file handling is easy
3: This line was added later
Total lines = 3
*/
