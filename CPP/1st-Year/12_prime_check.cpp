/*
 * Program : Prime number check
 * Idea    : A prime has no divisor from 2 up to its square root.
 * Time    : O(sqrt n)
 */

#include <iostream>
using namespace std;

bool is_prime(int n)
{
    if (n <= 1)
        return false;                   // 0, 1 and negatives are not prime

    for (int i = 2; i * i <= n; i++)    // i*i <= n means i <= sqrt(n)
        if (n % i == 0)
            return false;               // found a divisor, stop here

    return true;
}

int main()
{
    int n;
    cout << "Enter a number: ";
    cin >> n;
    cout << n << (is_prime(n) ? " is prime" : " is not prime") << endl;
    return 0;
}

/*
OUTPUT
------
Enter a number: 29
29 is prime
*/
