/*
 * Program : Compiler: simple lexical analyzer
 * Idea    : Read characters and group them into tokens: keyword, identifier, number, operator, symbol.
 * Time    : O(n)
 */

#include <iostream>
#include <string>
#include <set>
#include <cctype>
using namespace std;

void print(string type, string value)
{
    type.resize(11, ' ');           // same width, so the columns line up
    cout << type << value << endl;
}

int main()
{
    set<string> keywords = {"int", "float", "if", "else", "while", "return"};
    string code = "int total = a1 + 25;";
    size_t i = 0;
    cout << "Code: " << code << endl;

    while (i < code.size())
    {
        string word;
        if (isspace(code[i]))
            i++;                                        // ignore spaces
        else if (isalpha(code[i]) || code[i] == '_')
        {
            while (i < code.size() && (isalnum(code[i]) || code[i] == '_'))
                word += code[i++];                      // read the full word
            print(keywords.count(word) ? "Keyword" : "Identifier", word);
        }
        else if (isdigit(code[i]))
        {
            while (i < code.size() && isdigit(code[i]))
                word += code[i++];
            print("Number", word);
        }
        else
        {
            bool is_operator = string("+-*/=<>").find(code[i]) != string::npos;
            print(is_operator ? "Operator" : "Symbol", string(1, code[i]));
            i++;
        }
    }
    return 0;
}

/*
OUTPUT
------
Code: int total = a1 + 25;
Keyword    int
Identifier total
Operator   =
Identifier a1
Operator   +
Number     25
Symbol     ;
*/
