/*
 * Program : Hamiltonian cycle (backtracking)
 * Idea    : Visit each vertex exactly once and return to the start.
 * Time    : O(V!) worst
 */

#include <iostream>
#include <vector>
using namespace std;

const int V = 5;
bool graph[V][V] = {
    {0, 1, 0, 1, 0},
    {1, 0, 1, 1, 1},
    {0, 1, 0, 0, 1},
    {1, 1, 0, 0, 1},
    {0, 1, 1, 1, 0}
};
vector<int> path = {0};             // start from vertex 0
vector<bool> visited(V, false);

bool solve()
{
    if (path.size() == V)           // all visited: is there an edge back home?
        return graph[path.back()][path.front()];

    for (int v = 1; v < V; v++)
        if (!visited[v] && graph[path.back()][v])
        {
            path.push_back(v);
            visited[v] = true;
            if (solve())
                return true;
            path.pop_back();        // undo (backtrack)
            visited[v] = false;
        }
    return false;
}

int main()
{
    if (!solve())
    {
        cout << "No Hamiltonian cycle" << endl;
        return 0;
    }
    cout << "Hamiltonian cycle: ";
    for (int v : path)
        cout << v << " -> ";
    cout << path[0] << endl;
    return 0;
}

/*
OUTPUT
------
Hamiltonian cycle: 0 -> 1 -> 2 -> 4 -> 3 -> 0
*/
