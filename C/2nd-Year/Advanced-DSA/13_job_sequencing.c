/*
 * Program : Job sequencing with deadlines
 * Idea    : Take the most profitable job first and give it the latest free slot before its deadline.
 * Time    : O(n^2)
 */

#include <stdio.h>
#define N 5

struct Job
{
    char name;
    int deadline, profit;
};

int main()
{
    struct Job job[N] = {
        {'A', 2, 100}, {'B', 1, 19}, {'C', 2, 27}, {'D', 1, 25}, {'E', 3, 15}
    };
    char slot[N + 1] = {0};         // slot[1] = job done in hour 1, 0 = free
    int total = 0;

    // Sort by profit, highest first
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            if (job[j].profit < job[j + 1].profit)
            {
                struct Job temp = job[j];
                job[j] = job[j + 1];
                job[j + 1] = temp;
            }

    for (int i = 0; i < N; i++)
        for (int t = job[i].deadline; t >= 1; t--)  // latest slot first
            if (slot[t] == 0)
            {
                slot[t] = job[i].name;
                total += job[i].profit;
                break;
            }

    printf("Order:");
    for (int t = 1; t <= N; t++)
        if (slot[t])
            printf(" %c", slot[t]);
    printf("\nTotal profit = %d\n", total);
    return 0;
}

/*
OUTPUT
------
Order: C A E
Total profit = 142
*/
