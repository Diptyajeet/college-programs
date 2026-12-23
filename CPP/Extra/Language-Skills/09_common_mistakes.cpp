/*
 * Program : Common mistakes in C++
 * Idea    : Each part shows the wrong way in a comment and the correct way in code.
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

class Animal
{
public:
    // WRONG: ~Animal() {}   then "delete a" would skip ~Dog()
    virtual ~Animal() {}
    virtual string sound() const { return "..."; }
};

class Dog : public Animal
{
public:
    // override: the compiler checks that the parent really has this function
    string sound() const override { return "Woof"; }
    ~Dog() { cout << "   ~Dog() called" << endl; }
};

// WRONG: string speak(Animal a)     copies only the Animal part (slicing)
string speak(const Animal &a) { return a.sound(); }

int main()
{
    Animal *a = new Dog();
    cout << "1) Pass by reference: " << speak(*a) << endl;

    cout << "2) Virtual destructor:" << endl;
    delete a;

    // WRONG: for (int x : v) x *= 2;     x is only a copy
    vector<int> v = {1, 2, 3};
    for (int &x : v)
        x *= 2;
    cout << "3) Changed with &: " << v[0] << " " << v[1] << " " << v[2] << endl;

    // WRONG: if (m["Ravi"] == 0)         [] ADDS the key if it is missing
    map<string, int> m;
    if (m.find("Ravi") == m.end())
        cout << "4) Ravi not found, map size is still " << m.size() << endl;

    // WRONG: for (int i = 0; i <= v.size() - 1; i++)
    //        size() is unsigned, so for an empty vector size() - 1 is huge
    vector<int> none;
    int rounds = 0;
    for (size_t i = 0; i < none.size(); i++)
        rounds++;
    cout << "5) Rounds for an empty vector = " << rounds << endl;

    // WRONG: erasing inside a normal loop skips items or crashes
    v = {1, 2, 2, 3};
    for (auto it = v.begin(); it != v.end();)
        it = *it == 2 ? v.erase(it) : it + 1;       // erase returns the next one
    cout << "6) After removing 2:";
    for (int x : v)
        cout << " " << x;
    cout << endl;
    return 0;
}

/*
OUTPUT
------
1) Pass by reference: Woof
2) Virtual destructor:
   ~Dog() called
3) Changed with &: 2 4 6
4) Ravi not found, map size is still 0
5) Rounds for an empty vector = 0
6) After removing 2: 1 3
*/
