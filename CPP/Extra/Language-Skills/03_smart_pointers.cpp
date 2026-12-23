/*
 * Program : Smart pointers and RAII
 * Idea    : The object deletes itself when its owner goes away, so there is no memory leak.
 * Time    : O(1)
 */

#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Book
{
    string name;

public:
    Book(string n) : name(n) { cout << "  Open " << name << endl; }
    ~Book() { cout << "  Close " << name << endl; }     // destructor
    string title() { return name; }
};

int main()
{
    cout << "unique_ptr: only ONE owner" << endl;
    {
        unique_ptr<Book> a(new Book("C++"));    // C++14: make_unique<Book>("C++")
        cout << "  Reading " << a->title() << endl;
        unique_ptr<Book> b = move(a);           // give the ownership to b
        cout << "  a is " << (a ? "full" : "empty") << " now" << endl;
    }                                           // deleted here, no delete needed

    cout << "shared_ptr: MANY owners, deleted after the last one" << endl;
    {
        shared_ptr<Book> a = make_shared<Book>("DSA");
        {
            shared_ptr<Book> b = a;
            cout << "  Owners = " << a.use_count() << endl;
        }
        cout << "  Owners = " << a.use_count() << endl;

        weak_ptr<Book> w = a;                   // looks at it, but is not an owner
        cout << "  weak_ptr: owners still " << a.use_count()
             << (w.expired() ? ", gone" : ", alive") << endl;
    }
    return 0;
}

/*
OUTPUT
------
unique_ptr: only ONE owner
  Open C++
  Reading C++
  a is empty now
  Close C++
shared_ptr: MANY owners, deleted after the last one
  Open DSA
  Owners = 2
  Owners = 1
  weak_ptr: owners still 1, alive
  Close DSA
*/
