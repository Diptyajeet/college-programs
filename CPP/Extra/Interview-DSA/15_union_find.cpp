/*
 * Program : Union-Find (disjoint sets)
 * Idea    : Every group has one root. Same root = same group. Join two groups by joining their roots.
 * Time    : almost O(1) for each operation
 */

#include <iostream>
#include <vector>
#include <utility>
using namespace std;

class UnionFind
{
    vector<int> parent, size;       // the root of a group is its own parent

public:
    int groups;

    explicit UnionFind(int n) : parent(n), size(n, 1), groups(n)
    {
        for (int i = 0; i < n; i++)
            parent[i] = i;          // everybody starts alone
    }

    int find(int x)
    {
        if (parent[x] != x)
            parent[x] = find(parent[x]);    // path compression: point to the root
        return parent[x];
    }

    // Returns false if they were already together
    bool unite(int a, int b)
    {
        a = find(a);
        b = find(b);
        if (a == b)
            return false;
        if (size[a] < size[b])      // put the small group under the big one
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        groups--;
        return true;
    }
};

int main()
{
    vector<pair<int, int>> friends = {{0, 1}, {1, 2}, {3, 4}, {0, 2}};
    UnionFind u(6);
    for (auto &f : friends)
    {
        bool joined = u.unite(f.first, f.second);
        cout << "Join " << f.first << " and " << f.second << ": "
             << (joined ? "joined" : "already together") << endl;
    }
    cout << "Groups = " << u.groups << endl;
    cout << "0 and 2 together? " << (u.find(0) == u.find(2) ? "Yes" : "No") << endl;
    cout << "0 and 4 together? " << (u.find(0) == u.find(4) ? "Yes" : "No") << endl;
    return 0;
}

/*
OUTPUT
------
Join 0 and 1: joined
Join 1 and 2: joined
Join 3 and 4: joined
Join 0 and 2: already together
Groups = 3
0 and 2 together? Yes
0 and 4 together? No
*/
