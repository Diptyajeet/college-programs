/*
 * Program : Floyd-Warshall all-pairs shortest path
 * Idea    : For every pair (i, j), check if going through k is shorter.
 * Time    : O(V^3)
 */

#include <stdio.h>
#define V 4
#define INF 9999

int main()
{
    int d[V][V] = {
        {0, 3, INF, 7},
        {8, 0, 2, INF},
        {5, INF, 0, 1},
        {2, INF, INF, 0}
    };

    // k must be the OUTER loop: it is the vertex we pass through
    for (int k = 0; k < V; k++)
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];

    printf("Shortest distance between all pairs\n");
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
            printf("%4d", d[i][j]);
        printf("\n");
    }
    return 0;
}

/*
OUTPUT
------
Shortest distance between all pairs
   0   3   5   6
   5   0   2   3
   3   6   0   1
   2   5   7   0
*/
