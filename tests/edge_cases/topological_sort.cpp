#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/2nd-Year/Advanced-DSA/20_topological_sort.cpp"
#undef main

int main()
{
    CHECK(topological_sort({}).empty());                    // empty graph
    CHECK(topological_sort({{}}) == vector<int>({0}));      // single vertex
    CHECK(topological_sort({{0}}).empty());                 // it waits for itself
    CHECK(topological_sort({{1, 1}, {}}) == vector<int>({0, 1}));   // same edge twice
    CHECK(topological_sort({{1}, {0}, {}}).size() == 1);    // cycle of two
    return RESULT;
}
