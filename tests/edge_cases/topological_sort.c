#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/2nd-Year/Advanced-DSA/20_topological_sort.c"
#undef main

int main()
{
    int order[V];
    CHECK(topological_sort(order) == V);

    for (int a = 0; a < V; a++)             // no edges: 0 1 2 3 4 5
        for (int b = 0; b < V; b++)
            graph[a][b] = 0;
    CHECK(topological_sort(order) == V && order[0] == 0 && order[V - 1] == V - 1);

    graph[2][2] = 1;                        // 2 waits for itself
    CHECK(topological_sort(order) == V - 1);
    return RESULT;
}
