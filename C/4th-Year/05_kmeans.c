/*
 * Program : ML: K-means clustering
 * Idea    : Put each point in the nearest group, move the center to the group average, repeat.
 * Time    : O(n x k x rounds)
 */

#include <stdio.h>
#include <math.h>
#define N 6
#define K 2

int main()
{
    float data[N] = {2, 4, 6, 20, 24, 28};
    float center[K] = {2, 4};       // first guess
    int group[N];

    for (int round = 1; round <= 10; round++)
    {
        float sum[K] = {0};
        int count[K] = {0}, changed = 0;

        for (int i = 0; i < N; i++) // 1) join the nearest center
        {
            group[i] = fabs(data[i] - center[0]) <= fabs(data[i] - center[1]) ? 0 : 1;
            sum[group[i]] += data[i];
            count[group[i]]++;
        }
        for (int k = 0; k < K; k++) // 2) move the center to the average
        {
            float average = count[k] ? sum[k] / count[k] : center[k];
            if (fabs(average - center[k]) > 0.0001)
                changed = 1;
            center[k] = average;
        }
        printf("Round %d: centers = %.2f, %.2f\n", round, center[0], center[1]);
        if (!changed)
            break;                  // centers stopped moving
    }

    for (int k = 0; k < K; k++)
    {
        printf("Group %d:", k + 1);
        for (int i = 0; i < N; i++)
            if (group[i] == k)
                printf(" %.0f", data[i]);
        printf("\n");
    }
    return 0;
}

/*
OUTPUT
------
Round 1: centers = 2.00, 16.40
Round 2: centers = 4.00, 24.00
Round 3: centers = 4.00, 24.00
Group 1: 2 4 6
Group 2: 20 24 28
*/
