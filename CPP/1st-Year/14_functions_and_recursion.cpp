/*
 * Program : Functions and recursion
 * Idea    : A function is a reusable block. A recursive function calls itself until it reaches a base case.
 * Time    : sum O(n), fibonacci O(2^n)
 */

#include <iostream>
using namespace std;

double average(int a, int b, int c)
{
    return (a + b + c) / 3.0;
}

// Force of gravity: F = m x g.  g has a default value
double force(double mass, double g = 9.8)
{
    return mass * g;
}

// 1 + 2 + ... + n  =  (sum up to n-1) + n
int sum_natural(int n)
{
    if (n <= 0)                 // base case: stops the recursion
        return 0;
    return sum_natural(n - 1) + n;
}

// Series: 0 1 1 2 3 5 8 ...  each term = sum of the previous two
int fibonacci(int n)
{
    if (n <= 1) return 0;       // 1st term
    if (n == 2) return 1;       // 2nd term
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{
    int n;
    cout << "Enter n: ";
    cin >> n;

    cout << "Average of 4, 8, 9 = " << average(4, 8, 9) << endl;
    cout << "Force on 10 kg = " << force(10) << " N" << endl;
    cout << "Sum of first " << n << " numbers = " << sum_natural(n) << endl;
    cout << "Fibonacci series:";
    for (int i = 1; i <= n; i++)
        cout << " " << fibonacci(i);
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Enter n: 7
Average of 4, 8, 9 = 7
Force on 10 kg = 98 N
Sum of first 7 numbers = 28
Fibonacci series: 0 1 1 2 3 5 8
*/
