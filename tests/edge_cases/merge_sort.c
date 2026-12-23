#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/2nd-Year/Advanced-DSA/01_merge_sort.c"
#undef main

int main()
{
    int one[] = {5};
    merge_sort(one, 0, 0);
    CHECK(one[0] == 5);

    int same[] = {4, 4, 4, 4};
    merge_sort(same, 0, 3);
    for (int i = 0; i < 4; i++)
        CHECK(same[i] == 4);

    int mixed[] = {3, -1, 3, 0, -1, 9, 3};
    int sorted[] = {-1, -1, 0, 3, 3, 3, 9};
    merge_sort(mixed, 0, 6);
    for (int i = 0; i < 7; i++)
        CHECK(mixed[i] == sorted[i]);

    // empty array: nothing may be touched
    merge_sort(one, 0, -1);
    CHECK(one[0] == 5);
    return RESULT;
}
