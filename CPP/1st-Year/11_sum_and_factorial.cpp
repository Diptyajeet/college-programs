/*
 * Program : Sum and factorial using three kinds of loops
 * Idea    : Sum starts from 0 and adds. Factorial starts from 1 and multiplies.
 * Time    : O(n)
 */

#include <iostream>
using namespace std;

int main()
{
    int n;
    cout << "Enter a number: ";
    cin >> n;

    // 1) for loop: best when we know how many times to repeat
    int sum = 0;
    for (int i = 1; i <= n; i++)
        sum += i;
    cout << "Sum using for loop = " << sum << endl;

    // 2) while loop: checks the condition BEFORE each round
    long long fact = 1;                 // long long holds bigger numbers
    int i = 1;
    while (i <= n)
    {
        fact *= i;
        i++;
    }
    cout << "Factorial using while loop = " << fact << endl;

    // 3) do-while loop: runs at least once, checks AFTER each round
    sum = 0;
    i = 1;
    do
    {
        sum += i;
        i++;
    } while (i <= n);
    cout << "Sum using do-while loop = " << sum << endl;
    return 0;
}

/*
OUTPUT
------
Enter a number: 5
Sum using for loop = 15
Factorial using while loop = 120
Sum using do-while loop = 15
*/
