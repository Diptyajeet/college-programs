/*
 * Program : Union-Find (disjoint sets)
 * Idea    : Every group has one root. Same root = same group. Join two groups by joining their roots.
 * Time    : almost O(1) for each operation
 */

#include <stdio.h>
#define N 6

int parent[N], size[N];             // the root of a group is its own parent
int groups;

void make_groups()
{
    for (int i = 0; i < N; i++)     // everybody starts alone
    {
        parent[i] = i;
        size[i] = 1;
    }
    groups = N;
}

int find(int x)
{
    if (parent[x] != x)
        parent[x] = find(parent[x]);    // path compression: point to the root
    return parent[x];
}

// Returns 1 if two groups were joined, 0 if they were already together
int unite(int a, int b)
{
    a = find(a);
    b = find(b);
    if (a == b)
        return 0;
    if (size[a] < size[b])          // put the small group under the big one
    {
        int temp = a;
        a = b;
        b = temp;
    }
    parent[b] = a;
    size[a] += size[b];
    groups--;
    return 1;
}

int main()
{
    int friends[4][2] = {{0, 1}, {1, 2}, {3, 4}, {0, 2}};
    make_groups();
    for (int i = 0; i < 4; i++)
    {
        int a = friends[i][0], b = friends[i][1];
        printf("Join %d and %d: %s\n", a, b, unite(a, b) ? "joined" : "already together");
    }
    printf("Groups = %d\n", groups);
    printf("0 and 2 together? %s\n", find(0) == find(2) ? "Yes" : "No");
    printf("0 and 4 together? %s\n", find(0) == find(4) ? "Yes" : "No");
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
