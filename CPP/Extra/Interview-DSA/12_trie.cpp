/*
 * Program : Trie (prefix tree)
 * Idea    : Each node is one letter, so words with the same start share the same path.
 * Time    : O(length of the word)
 */

#include <iostream>
#include <string>
#include <map>
#include <memory>
using namespace std;

class Trie
{
    struct Node
    {
        map<char, unique_ptr<Node>> child;  // letter -> next node
        bool is_word = false;               // true = a word ends here
    };
    Node root;

    // Follows the letters. nullptr means the path does not exist.
    const Node *walk(const string &text) const
    {
        const Node *p = &root;
        for (char ch : text)
        {
            auto it = p->child.find(ch);
            if (it == p->child.end())
                return nullptr;
            p = it->second.get();
        }
        return p;
    }

public:
    void insert(const string &word)
    {
        Node *p = &root;
        for (char ch : word)
        {
            if (!p->child[ch])
                p->child[ch].reset(new Node());
            p = p->child[ch].get();
        }
        p->is_word = true;
    }

    bool has_word(const string &text) const
    {
        const Node *p = walk(text);
        return p && p->is_word;
    }

    bool has_prefix(const string &text) const { return walk(text) != nullptr; }
};

int main()
{
    Trie t;
    for (string word : {"car", "card", "care"})
        t.insert(word);
    cout << "Words: car card care" << endl;

    for (string s : {"car", "ca", "dog"})
        cout << s << ": word = " << (t.has_word(s) ? "Yes" : "No")
             << ", prefix = " << (t.has_prefix(s) ? "Yes" : "No") << endl;
    return 0;
}

/*
OUTPUT
------
Words: car card care
car: word = Yes, prefix = Yes
ca: word = No, prefix = Yes
dog: word = No, prefix = No
*/
