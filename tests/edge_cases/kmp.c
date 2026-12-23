#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/Extra/Interview-DSA/14_kmp.c"
#undef main

int main()
{
    int found[MAX];
    CHECK(kmp("", "A", found) == 0);        // empty text
    CHECK(kmp("ABC", "", found) == 0);      // empty pattern
    CHECK(kmp("A", "A", found) == 1 && found[0] == 0);
    CHECK(kmp("AB", "ABC", found) == 0);    // pattern is longer
    CHECK(kmp("AAAA", "AA", found) == 3 && found[2] == 2);  // matches overlap
    CHECK(kmp("AABAAAB", "AAAB", found) == 1 && found[0] == 3);
    return RESULT;
}
