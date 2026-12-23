/*
 * Program : Copy and move
 * Idea    : Copy makes a second set of data. Move only hands over the existing data, so it is fast.
 * Time    : copy O(n), move O(1)
 */

#include <iostream>
#include <utility>
#include <algorithm>
using namespace std;

class Buffer
{
    int size;
    int *data;

public:
    explicit Buffer(int n) : size(n), data(new int[n]()) {}
    ~Buffer() { delete[] data; }

    // Copy constructor: make new memory and copy everything
    Buffer(const Buffer &other) : size(other.size), data(new int[other.size])
    {
        copy(other.data, other.data + size, data);
        cout << "Copied " << size << " numbers" << endl;
    }

    // Move constructor: take the memory, leave the other one empty
    Buffer(Buffer &&other) noexcept : size(other.size), data(other.data)
    {
        other.size = 0;
        other.data = nullptr;
        cout << "Moved (nothing copied)" << endl;
    }

    // One assignment for both: "other" is already a copy or a moved object
    Buffer &operator=(Buffer other)
    {
        swap(size, other.size);
        swap(data, other.data);
        return *this;
    }

    int length() const { return size; }
};

int main()
{
    Buffer a(1000);
    Buffer b = a;                   // copy: a is still full
    cout << "a = " << a.length() << ", b = " << b.length() << endl;

    Buffer c = move(a);             // move: a is empty after this
    cout << "a = " << a.length() << ", c = " << c.length() << endl;

    b = move(c);
    cout << "b = " << b.length() << ", c = " << c.length() << endl;
    // Tip: use vector and string, then you do not need to write any of this
    return 0;
}

/*
OUTPUT
------
Copied 1000 numbers
a = 1000, b = 1000
Moved (nothing copied)
a = 0, c = 1000
Moved (nothing copied)
b = 1000, c = 0
*/
