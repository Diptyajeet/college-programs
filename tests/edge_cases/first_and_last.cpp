#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/Extra/Interview-DSA/05_first_and_last.cpp"
#undef main

int main()
{
    vector<int> same = {4, 4, 4, 4};
    CHECK(find_position({}, 5, true) == -1);
    CHECK(find_position({5}, 5, true) == 0 && find_position({5}, 5, false) == 0);
    CHECK(find_position({5}, 7, true) == -1);
    CHECK(find_position(same, 4, true) == 0 && find_position(same, 4, false) == 3);
    return RESULT;
}
