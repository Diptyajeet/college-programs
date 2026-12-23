/*
 * Program : String length, reverse, palindrome and vowels
 * Idea    : A string is a list of characters, so we can visit it with a loop.
 * Time    : O(n)
 */

#include <iostream>
#include <string>
using namespace std;

int main()
{
    string word, reversed;              // string grows by itself
    cout << "Enter a word: ";
    cin >> word;

    int vowels = 0;
    for (char ch : word)
    {
        reversed = ch + reversed;       // add each letter at the front
        if (string("aeiouAEIOU").find(ch) != string::npos)  // npos = not found
            vowels++;
    }

    cout << "Length = " << word.length() << endl;
    cout << "Reverse = " << reversed << endl;
    cout << "Vowels = " << vowels << endl;

    if (word == reversed)               // == works directly on strings
        cout << word << " is a palindrome" << endl;
    else
        cout << word << " is not a palindrome" << endl;
    return 0;
}

/*
OUTPUT
------
Enter a word: madam
Length = 5
Reverse = madam
Vowels = 2
madam is a palindrome
*/
