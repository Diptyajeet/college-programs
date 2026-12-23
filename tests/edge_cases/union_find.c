#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/Extra/Interview-DSA/15_union_find.c"
#undef main

int main()
{
    make_groups();
    CHECK(groups == N);
    CHECK(unite(2, 2) == 0);                // same element
    CHECK(unite(0, 1) == 1 && unite(1, 0) == 0);    // same pair again
    for (int i = 0; i < N; i++)
        unite(0, i);
    CHECK(groups == 1 && find(0) == find(N - 1) && size[find(0)] == N);
    return RESULT;
}
