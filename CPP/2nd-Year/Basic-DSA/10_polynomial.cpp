/*
 * Program : Polynomial addition and multiplication
 * Idea    : Index = power, value = coefficient. So {5,0,3} means 5 + 3x^2.
 * Time    : add O(n), multiply O(n*m)
 */

#include <iostream>
#include <vector>
using namespace std;

class Polynomial
{
    vector<int> c;                  // c[i] = coefficient of x^i

public:
    Polynomial(vector<int> values) : c(values) {}

    // Operator overloading: we decide what + and * mean here
    // (this simple version expects both to have the same size for +)
    Polynomial operator+(const Polynomial &other) const
    {
        vector<int> r(c.size());
        for (size_t i = 0; i < c.size(); i++)
            r[i] = c[i] + other.c[i];       // add the same powers
        return Polynomial(r);
    }

    Polynomial operator*(const Polynomial &other) const
    {
        vector<int> r(c.size() + other.c.size() - 1, 0);
        for (size_t i = 0; i < c.size(); i++)
            for (size_t j = 0; j < other.c.size(); j++)
                r[i + j] += c[i] * other.c[j];  // x^i * x^j = x^(i+j)
        return Polynomial(r);
    }

    void print(string name) const
    {
        bool first = true;
        cout << name << " = ";
        for (size_t i = 0; i < c.size(); i++)
        {
            if (c[i] == 0)
                continue;                   // skip empty terms
            if (!first)
                cout << " + ";
            cout << c[i];
            if (i > 0)
                cout << "x^" << i;
            first = false;
        }
        cout << endl;
    }
};

int main()
{
    Polynomial a({5, 0, 3});        // 5 + 3x^2
    Polynomial b({1, 2, 4});        // 1 + 2x + 4x^2
    a.print("A");
    b.print("B");
    (a + b).print("A + B");
    (a * b).print("A x B");
    return 0;
}

/*
OUTPUT
------
A = 5 + 3x^2
B = 1 + 2x^1 + 4x^2
A + B = 6 + 2x^1 + 7x^2
A x B = 5 + 10x^1 + 23x^2 + 6x^3 + 12x^4
*/
