/*
 * Program : Simple interest
 * Idea    : SI = (P x R x T) / 100.
 * Time    : O(1)
 */

#include <iostream>
using namespace std;

int main()
{
    double principal, rate, time;
    cout << "Enter principal, rate and time: ";
    cin >> principal >> rate >> time;

    double interest = (principal * rate * time) / 100;

    cout << "Simple interest = " << interest << endl;
    cout << "Total amount = " << principal + interest << endl;
    return 0;
}

/*
OUTPUT
------
Enter principal, rate and time: 1000 5 2
Simple interest = 100
Total amount = 1100
*/
