#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/Extra/Interview-DSA/05_first_and_last.c"
#undef main

int main()
{
    int one[] = {5}, same[] = {4, 4, 4, 4}, a[] = {1, 3, 3, 9};
    CHECK(find(one, 0, 5, 1) == -1);        // empty array
    CHECK(find(one, 1, 5, 1) == 0 && find(one, 1, 5, 0) == 0);
    CHECK(find(one, 1, 7, 1) == -1);
    CHECK(find(same, 4, 4, 1) == 0 && find(same, 4, 4, 0) == 3);
    CHECK(find(a, 4, 1, 1) == 0 && find(a, 4, 9, 0) == 3);
    CHECK(find(a, 4, 3, 1) == 1 && find(a, 4, 3, 0) == 2);
    return RESULT;
}
