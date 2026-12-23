#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/Extra/Interview-DSA/14_kmp.cpp"
#undef main

int main()
{
    CHECK(kmp("", "A").empty());            // empty text
    CHECK(kmp("ABC", "").empty());          // empty pattern
    CHECK(kmp("A", "A") == vector<int>({0}));
    CHECK(kmp("AB", "ABC").empty());        // pattern is longer
    CHECK(kmp("AAAA", "AA") == vector<int>({0, 1, 2}));     // matches overlap
    CHECK(kmp("AABAAAB", "AAAB") == vector<int>({3}));
    return RESULT;
}
