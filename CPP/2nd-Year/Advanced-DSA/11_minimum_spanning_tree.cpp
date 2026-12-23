/*
 * Program : Minimum spanning tree: Prim and Kruskal
 * Idea    : Prim grows one tree. Kruskal takes the cheapest edge that does not make a cycle.
 * Time    : Prim O(V^2), Kruskal O(E log E)
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge
{
    int a, b, cost;
};

const int V = 5;
vector<Edge> edges = {
    {0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}
};

void prim()
{
    vector<bool> in_tree(V, false);
    in_tree[0] = true;              // the tree starts from vertex 0
    int total = 0;

    cout << "Prim:" << endl;
    for (int count = 1; count < V; count++)
    {
        const Edge *best = nullptr;
        for (const Edge &e : edges)     // cheapest edge going OUT of the tree
            if (in_tree[e.a] != in_tree[e.b] && (!best || e.cost < best->cost))
                best = &e;
        in_tree[best->a] = in_tree[best->b] = true;
        total += best->cost;
        cout << "  " << best->a << " - " << best->b << "  cost " << best->cost << endl;
    }
    cout << "  Total = " << total << endl;
}

vector<int> group_of(V);            // vertices in the same tree share a group

int find_group(int x)
{
    return group_of[x] == x ? x : group_of[x] = find_group(group_of[x]);
}

void kruskal()
{
    for (int i = 0; i < V; i++)
        group_of[i] = i;            // every vertex starts alone
    sort(edges.begin(), edges.end(),
         [](const Edge &x, const Edge &y) { return x.cost < y.cost; });

    int total = 0;
    cout << "Kruskal:" << endl;
    for (const Edge &e : edges)     // cheapest edge first
    {
        int ga = find_group(e.a), gb = find_group(e.b);
        if (ga == gb)
            continue;               // same group: it would make a cycle
        group_of[ga] = gb;          // join the two groups
        total += e.cost;
        cout << "  " << e.a << " - " << e.b << "  cost " << e.cost << endl;
    }
    cout << "  Total = " << total << endl;
}

int main()
{
    prim();
    kruskal();
    return 0;
}

/*
OUTPUT
------
Prim:
  0 - 1  cost 2
  1 - 2  cost 3
  1 - 4  cost 5
  0 - 3  cost 6
  Total = 16
Kruskal:
  0 - 1  cost 2
  1 - 2  cost 3
  1 - 4  cost 5
  0 - 3  cost 6
  Total = 16
*/
