#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/2nd-Year/Basic-DSA/07_doubly_linked_list.c"
#undef main

int main()
{
    // empty list
    delete_value(5);
    CHECK(head == NULL && tail == NULL);

    // single element: head and tail are the same node
    insert_end(5);
    CHECK(head == tail && head->prev == NULL && head->next == NULL);
    delete_value(5);
    CHECK(head == NULL && tail == NULL);

    // duplicates, then the first and the last node
    insert_end(7);
    insert_end(7);
    insert_end(8);
    delete_value(7);
    CHECK(head->data == 7 && head->prev == NULL && head->next == tail);
    delete_value(8);
    CHECK(head == tail && tail->next == NULL);
    free_list();
    CHECK(head == NULL && tail == NULL);
    return RESULT;
}
