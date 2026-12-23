/*
 * Program : Graph traversal: BFS and DFS
 * Idea    : BFS uses a queue and goes level by level. DFS goes deep first using recursion.
 * Time    : O(V^2) with a matrix
 */

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Adjacency list: graph[u] = all neighbours of u.
// With a list the time is O(V + E), faster than a matrix.
vector<vector<int>> graph = {
    {1, 2}, {0, 3, 4}, {0, 4}, {1, 5}, {1, 2, 5}, {3, 4}
};

void bfs(int start)
{
    vector<bool> visited(graph.size(), false);
    queue<int> q;
    visited[start] = true;
    q.push(start);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v : graph[u])
            if (!visited[v])
            {
                visited[v] = true;  // mark now, so it is not added twice
                q.push(v);
            }
    }
}

void dfs(int u, vector<bool> &visited)
{
    visited[u] = true;
    cout << u << " ";
    for (int v : graph[u])
        if (!visited[v])
            dfs(v, visited);
}

int main()
{
    vector<bool> visited(graph.size(), false);
    cout << "BFS from 0: ";
    bfs(0);
    cout << "\nDFS from 0: ";
    dfs(0, visited);
    cout << endl;
    return 0;
}

/*
OUTPUT
------
BFS from 0: 0 1 2 3 4 5
DFS from 0: 0 1 3 5 4 2
*/
