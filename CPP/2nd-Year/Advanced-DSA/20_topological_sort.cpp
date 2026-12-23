/*
 * Program : Topological sort (Kahn)
 * Idea    : Take a vertex that waits for nothing, then remove its arrows. If some vertices are left, there is a cycle.
 * Time    : O(V + E), with a matrix O(V^2)
 */

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// graph[a] = all vertices that must come after a
// The answer is shorter than the graph if there is a cycle
vector<int> topological_sort(const vector<vector<int>> &graph)
{
    vector<int> in_degree(graph.size(), 0);     // arrows coming in = things to wait for
    for (const vector<int> &next : graph)
        for (int b : next)
            in_degree[b]++;

    queue<int> ready;
    for (size_t v = 0; v < graph.size(); v++)   // these wait for nothing
        if (in_degree[v] == 0)
            ready.push(v);

    vector<int> order;
    while (!ready.empty())
    {
        int a = ready.front();
        ready.pop();
        order.push_back(a);
        for (int b : graph[a])
            if (--in_degree[b] == 0)            // it does not wait any more
                ready.push(b);
    }
    return order;
}

void show(const vector<vector<int>> &graph)
{
    vector<int> order = topological_sort(graph);
    if (order.size() < graph.size())
    {
        cout << "Not possible, there is a cycle" << endl;
        return;
    }
    cout << "Order:";
    for (int v : order)
        cout << " " << v;
    cout << endl;
}

int main()
{
    vector<vector<int>> graph = {{}, {}, {3}, {1}, {0, 1}, {0, 2}};
    cout << "Edges: 2->3 3->1 4->0 4->1 5->0 5->2" << endl;
    show(graph);
    cout << "Add 1->2, so 1, 2 and 3 wait for each other" << endl;
    graph[1].push_back(2);
    show(graph);
    return 0;
}

/*
OUTPUT
------
Edges: 2->3 3->1 4->0 4->1 5->0 5->2
Order: 4 5 0 2 3 1
Add 1->2, so 1, 2 and 3 wait for each other
Not possible, there is a cycle
*/
