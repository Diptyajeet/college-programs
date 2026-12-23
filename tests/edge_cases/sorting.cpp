#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/2nd-Year/Advanced-DSA/01_merge_sort.cpp"
#undef main

#include <algorithm>

// Quick sort and heap sort are in other files, so rename those main functions too
#define main quick_main
#include "CPP/2nd-Year/Advanced-DSA/02_quick_sort.cpp"
#undef main
#define main heap_main
#include "CPP/2nd-Year/Advanced-DSA/03_heap_sort.cpp"
#undef main

int main()
{
    // empty, single element, all equal, duplicates with negative numbers
    vector<vector<int>> cases = {{}, {5}, {4, 4, 4, 4}, {3, -1, 3, 0, -1, 9, 3}, {3, 2, 1}};
    for (const vector<int> &a : cases)
    {
        vector<int> correct = a, m = a, q = a, h = a;
        sort(correct.begin(), correct.end());
        merge_sort(m, 0, (int)m.size() - 1);
        quick_sort(q, 0, (int)q.size() - 1);
        heap_sort(h);
        CHECK(m == correct);
        CHECK(q == correct);
        CHECK(h == correct);
    }
    return RESULT;
}
