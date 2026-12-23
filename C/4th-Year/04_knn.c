/*
 * Program : ML: K-nearest neighbours
 * Idea    : Look at the K closest known points and take the majority vote.
 * Time    : O(n log n) or O(n x k)
 */

#include <stdio.h>
#define N 6
#define K 3

struct Point
{
    float x, y;
    char label;
};

int main()
{
    struct Point p[N] = {
        {1, 1, 'A'}, {2, 1, 'A'}, {1, 2, 'A'},
        {6, 6, 'B'}, {7, 6, 'B'}, {6, 7, 'B'}
    };
    float x = 5, y = 5;             // which group is this point in?
    int used[N] = {0}, votes_a = 0, votes_b = 0;

    for (int round = 0; round < K; round++)     // find K nearest, one by one
    {
        int nearest = -1;
        float best = 0;
        for (int i = 0; i < N; i++)
        {
            // squared distance is enough for comparing
            float d = (p[i].x - x) * (p[i].x - x) + (p[i].y - y) * (p[i].y - y);
            if (!used[i] && (nearest == -1 || d < best))
            {
                nearest = i;
                best = d;
            }
        }
        used[nearest] = 1;
        printf("Neighbour (%.0f, %.0f) is %c\n",
               p[nearest].x, p[nearest].y, p[nearest].label);
        if (p[nearest].label == 'A') votes_a++;
        else                         votes_b++;
    }
    printf("Point (%.0f, %.0f) belongs to %c\n", x, y, votes_a > votes_b ? 'A' : 'B');
    return 0;
}

/*
OUTPUT
------
Neighbour (6, 6) is B
Neighbour (7, 6) is B
Neighbour (6, 7) is B
Point (5, 5) belongs to B
*/
