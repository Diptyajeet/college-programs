/*
 * Program : Graph coloring (backtracking)
 * Idea    : Neighbours must not share a color. Try colors one by one and undo when stuck.
 * Time    : O(m^V)
 */

#include <iostream>
#include <vector>
using namespace std;

const int COLORS = 3;
vector<vector<int>> graph = {{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}};  // neighbours
vector<int> color(4, 0);            // 0 = no color yet

bool is_safe(int v, int c)
{
    for (int neighbour : graph[v])
        if (color[neighbour] == c)
            return false;
    return true;
}

bool solve(size_t v)
{
    if (v == graph.size())
        return true;                // everything is colored
    for (int c = 1; c <= COLORS; c++)
        if (is_safe(v, c))
        {
            color[v] = c;
            if (solve(v + 1))
                return true;
            color[v] = 0;           // undo and try the next color
        }
    return false;
}

int main()
{
    if (!solve(0))
        cout << "Not possible with " << COLORS << " colors" << endl;
    else
        for (size_t i = 0; i < color.size(); i++)
            cout << "Vertex " << i << " -> Color " << color[i] << endl;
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
