#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/2nd-Year/Basic-DSA/08_circular_linked_list.c"
#undef main

int main()
{
    // empty list
    delete_first();
    display();
    CHECK(last == NULL);

    // single element points to itself
    insert_end(5);
    CHECK(last->next == last);
    delete_first();
    CHECK(last == NULL);

    // duplicates
    insert_end(7);
    insert_end(7);
    CHECK(last->next != last && last->next->next == last);
    delete_first();
    CHECK(last->data == 7 && last->next == last);
    free_list();
    CHECK(last == NULL);
    return RESULT;
}
