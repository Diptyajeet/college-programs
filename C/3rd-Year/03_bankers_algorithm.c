/*
 * Program : OS: Banker's algorithm (deadlock avoidance)
 * Idea    : Find an order in which every process can finish with the available resources.
 * Time    : O(n^2 x m)
 */

#include <stdio.h>
#define P 5                         // processes
#define R 3                         // resource types

int main()
{
    int allocated[P][R] = {{0,1,0}, {2,0,0}, {3,0,2}, {2,1,1}, {0,0,2}};
    int maximum[P][R]   = {{7,5,3}, {3,2,2}, {9,0,2}, {2,2,2}, {4,3,3}};
    int available[R] = {3, 3, 2};
    int finished[P] = {0}, order[P], count = 0, progress = 1;

    while (count < P && progress)
    {
        progress = 0;
        for (int i = 0; i < P; i++)
        {
            if (finished[i])
                continue;
            int can_run = 1;
            for (int j = 0; j < R; j++)     // need = maximum - allocated
                if (maximum[i][j] - allocated[i][j] > available[j])
                    can_run = 0;

            if (can_run)
            {
                for (int j = 0; j < R; j++)
                    available[j] += allocated[i][j];    // it returns everything
                finished[i] = 1;
                order[count++] = i;
                progress = 1;
            }
        }
    }

    if (count < P)
    {
        printf("System is NOT safe (deadlock possible)\n");
        return 0;
    }
    printf("System is safe\nSafe order:");
    for (int i = 0; i < P; i++)
        printf(" P%d", order[i]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
System is safe
Safe order: P1 P3 P4 P0 P2
*/
