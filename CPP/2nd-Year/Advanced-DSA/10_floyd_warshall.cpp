/*
 * Program : Floyd-Warshall all-pairs shortest path
 * Idea    : For every pair (i, j), check if going through k is shorter.
 * Time    : O(V^3)
 */

#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

int main()
{
    const int INF = 9999;
    vector<vector<int>> d = {
        {0, 3, INF, 7},
        {8, 0, 2, INF},
        {5, INF, 0, 1},
        {2, INF, INF, 0}
    };
    int V = d.size();

    // k must be the OUTER loop: it is the vertex we pass through
    for (int k = 0; k < V; k++)
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

    cout << "Shortest distance between all pairs" << endl;
    for (auto &row : d)
    {
        for (int x : row)
            cout << setw(4) << x;
        cout << endl;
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
