/*
 * Program : Graph coloring (backtracking)
 * Idea    : Neighbours must not share a color. Try colors one by one and undo when stuck.
 * Time    : O(m^V)
 */

#include <stdio.h>
#define V 4
#define COLORS 3

int graph[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};
int color[V];                       // 0 = no color yet

int is_safe(int v, int c)
{
    for (int i = 0; i < V; i++)
        if (graph[v][i] && color[i] == c)
            return 0;               // a neighbour already has this color
    return 1;
}

int solve(int v)
{
    if (v == V)
        return 1;                   // everything is colored
    for (int c = 1; c <= COLORS; c++)
        if (is_safe(v, c))
        {
            color[v] = c;
            if (solve(v + 1))
                return 1;
            color[v] = 0;           // undo and try the next color
        }
    return 0;
}

int main()
{
    if (!solve(0))
        printf("Not possible with %d colors\n", COLORS);
    else
        for (int i = 0; i < V; i++)
            printf("Vertex %d -> Color %d\n", i, color[i]);
    return 0;
}

/*
OUTPUT
------
Vertex 0 -> Color 1
Vertex 1 -> Color 2
Vertex 2 -> Color 3
Vertex 3 -> Color 2
*/
