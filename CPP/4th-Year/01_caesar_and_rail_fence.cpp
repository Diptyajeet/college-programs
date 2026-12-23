/*
 * Program : Cryptography: substitution and transposition
 * Idea    : Caesar replaces each letter with one 3 places ahead. Rail fence only changes the order of letters.
 * Time    : O(n)
 */

#include <iostream>
#include <string>
using namespace std;

string caesar(string text, int key)
{
    for (char &ch : text)           // & lets us change the letter
        if (isupper(ch))
            ch = (ch - 'A' + key + 26) % 26 + 'A';  // % 26: after Z comes A
    return text;
}

// Rail fence with 2 rails: even positions first, then odd positions
string rail_fence(const string &text)
{
    string even, odd;
    for (size_t i = 0; i < text.size(); i++)
        (i % 2 == 0 ? even : odd) += text[i];
    return even + odd;
}

string rail_fence_decrypt(const string &secret)
{
    string text = secret;
    size_t k = 0;
    for (size_t i = 0; i < text.size(); i += 2) text[i] = secret[k++];
    for (size_t i = 1; i < text.size(); i += 2) text[i] = secret[k++];
    return text;
}

int main()
{
    string text = "HELLOWORLD";
    cout << "Plain text:  " << text << endl;

    string secret = caesar(text, 3);    // a negative key decrypts
    cout << "Caesar:      " << secret << " -> " << caesar(secret, -3) << endl;

    secret = rail_fence(text);
    cout << "Rail fence:  " << secret << " -> " << rail_fence_decrypt(secret) << endl;
    return 0;
}

/*
OUTPUT
------
Plain text:  HELLOWORLD
Caesar:      KHOORZRUOG -> HELLOWORLD
Rail fence:  HLOOLELWRD -> HELLOWORLD
*/
