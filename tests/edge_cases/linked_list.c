#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/2nd-Year/Basic-DSA/06_linked_list.c"
#undef main

int main()
{
    // empty list
    delete_value(5);
    reverse();
    CHECK(head == NULL);

    // single element
    insert_end(5);
    reverse();
    CHECK(head->data == 5 && head->next == NULL);
    delete_value(5);
    CHECK(head == NULL);

    // duplicates: only the first one is deleted
    insert_end(7);
    insert_end(7);
    insert_end(8);
    delete_value(7);
    CHECK(head->data == 7 && head->next->data == 8 && head->next->next == NULL);

    // value that is not in the list, and the last value
    delete_value(100);
    delete_value(8);
    CHECK(head->data == 7 && head->next == NULL);
    free_list();
    CHECK(head == NULL);
    return RESULT;
}
