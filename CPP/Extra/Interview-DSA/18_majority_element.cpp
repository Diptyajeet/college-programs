/*
 * Program : Majority element (Boyer-Moore voting)
 * Idea    : Same number: +1 vote, other number: -1. A number that appears more than n/2 times always wins.
 * Time    : O(n), extra space O(1)
 */

#include <iostream>
#include <vector>
using namespace std;

// Returns true if some number appears more than n/2 times
bool majority(const vector<int> &a, int &answer)
{
    int candidate = 0, votes = 0, count = 0, n = a.size();
    for (int x : a)
    {
        if (votes == 0)
            candidate = x;                  // start again with a new candidate
        votes += (x == candidate) ? 1 : -1;
    }

    for (int x : a)                         // the candidate can be wrong, so count it
        if (x == candidate)
            count++;
    answer = candidate;
    return count > n / 2;
}

int main()
{
    int x;
    if (majority({2, 7, 2, 2, 5, 2, 7}, x))
        cout << "2 7 2 2 5 2 7: majority is " << x << endl;
    if (!majority({1, 2, 3, 1}, x))
        cout << "1 2 3 1: no majority" << endl;
    return 0;
}

/*
OUTPUT
------
2 7 2 2 5 2 7: majority is 2
1 2 3 1: no majority
*/
