/*
 * Program : Class templates
 * Idea    : Write the class once and use it with int, string or any other type.
 * Time    : O(1)
 */

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;

template <typename T>               // T is replaced by a real type later
class Stack
{
    vector<T> items;

public:
    void push(const T &value) { items.push_back(value); }

    T pop()
    {
        if (items.empty())
            throw runtime_error("Stack is empty");
        T value = items.back();
        items.pop_back();
        return value;
    }

    bool empty() const { return items.empty(); }
};

// Template with two types
template <typename A, typename B>
void show(const A &a, const B &b)
{
    cout << a << " and " << b << endl;
}

int main()
{
    Stack<int> numbers;             // T = int
    numbers.push(10);
    numbers.push(20);
    cout << "Popped " << numbers.pop() << endl;

    Stack<string> words;            // T = string, same class
    words.push("hello");
    words.push("world");
    while (!words.empty())
        cout << "Popped " << words.pop() << endl;

    show(5, "five");                // the compiler finds the types itself
    show('A', 3.5);
    return 0;
}

/*
OUTPUT
------
Popped 20
Popped world
Popped hello
5 and five
A and 3.5
*/
