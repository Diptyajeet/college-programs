/*
 * Program : Majority element (Boyer-Moore voting)
 * Idea    : Same number: +1 vote, other number: -1. A number that appears more than n/2 times always wins.
 * Time    : O(n), extra space O(1)
 */

#include <stdio.h>

// Returns 1 if some number appears more than n/2 times
int majority(int a[], int n, int *answer)
{
    int candidate = 0, votes = 0, count = 0;
    for (int i = 0; i < n; i++)
    {
        if (votes == 0)
            candidate = a[i];               // start again with a new candidate
        votes += (a[i] == candidate) ? 1 : -1;
    }

    for (int i = 0; i < n; i++)             // the candidate can be wrong, so count it
        if (a[i] == candidate)
            count++;
    *answer = candidate;
    return count > n / 2;
}

int main()
{
    int a[] = {2, 7, 2, 2, 5, 2, 7}, b[] = {1, 2, 3, 1}, x;
    if (majority(a, 7, &x))
        printf("2 7 2 2 5 2 7: majority is %d\n", x);
    if (!majority(b, 4, &x))
        printf("1 2 3 1: no majority\n");
    return 0;
}

/*
OUTPUT
------
2 7 2 2 5 2 7: majority is 2
1 2 3 1: no majority
*/
