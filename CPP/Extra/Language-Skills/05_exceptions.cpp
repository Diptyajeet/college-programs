/*
 * Program : Exception handling
 * Idea    : throw reports a problem, catch handles it, and the program does not crash.
 */

#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;

// Our own exception
class LowBalance : public runtime_error
{
public:
    LowBalance() : runtime_error("Balance is too low") {}
};

double divide(double a, double b)
{
    if (b == 0)
        throw invalid_argument("Cannot divide by zero");
    return a / b;
}

int withdraw(int balance, int amount)
{
    if (amount > balance)
        throw LowBalance();
    return balance - amount;
}

int main()
{
    try
    {
        double answer = divide(10, 4);
        cout << "10 / 4 = " << answer << endl;
        answer = divide(10, 0);             // throws: jumps to catch from here
        cout << "10 / 0 = " << answer << " (this line never runs)" << endl;
    }
    catch (const invalid_argument &e)       // catch by reference
    {
        cout << "Error: " << e.what() << endl;
    }

    try
    {
        withdraw(500, 900);
    }
    catch (const LowBalance &e)             // special errors first
    {
        cout << "Bank error: " << e.what() << endl;
    }
    catch (const exception &e)              // then all other errors
    {
        cout << "Other error: " << e.what() << endl;
    }

    try
    {
        vector<int> v = {1, 2, 3};
        cout << v.at(10) << endl;           // at() checks the index, v[10] does not
    }
    catch (const out_of_range &)
    {
        cout << "Error: index is outside the vector" << endl;
    }
    cout << "Program is still running" << endl;
    return 0;
}

/*
OUTPUT
------
10 / 4 = 2.5
Error: Cannot divide by zero
Bank error: Balance is too low
Error: index is outside the vector
Program is still running
*/
