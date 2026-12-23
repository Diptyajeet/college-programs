#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/Extra/Interview-DSA/15_union_find.cpp"
#undef main

int main()
{
    UnionFind one(1);
    CHECK(one.groups == 1 && one.find(0) == 0);

    UnionFind u(1000);
    CHECK(!u.unite(2, 2));                  // same element
    CHECK(u.unite(0, 1) && !u.unite(1, 0)); // same pair again
    for (int i = 0; i < 1000; i++)
        u.unite(0, i);
    CHECK(u.groups == 1 && u.find(0) == u.find(999));
    return RESULT;
}
