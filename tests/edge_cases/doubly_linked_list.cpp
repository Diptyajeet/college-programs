#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/2nd-Year/Basic-DSA/07_doubly_linked_list.cpp"
#undef main

#include <sstream>

// Returns what the list prints, as text
template <typename List>
string shown(List &list)
{
    stringstream text;
    streambuf *screen = cout.rdbuf(text.rdbuf());   // cout writes to text now
    list.display();
    cout.rdbuf(screen);                             // back to the screen
    return text.str();
}

int main()
{
    DoublyList list;
    list.delete_value(5);                   // empty list
    CHECK(shown(list) == "Forward: \nBackward:\n");

    list.insert_end(5);                     // single element
    CHECK(shown(list) == "Forward:  5\nBackward: 5\n");
    list.delete_value(5);
    CHECK(shown(list) == "Forward: \nBackward:\n");

    list.insert_end(7);                     // duplicates, then the last node
    list.insert_end(7);
    list.insert_end(8);
    list.delete_value(7);
    CHECK(shown(list) == "Forward:  7 8\nBackward: 8 7\n");
    list.delete_value(8);
    CHECK(shown(list) == "Forward:  7\nBackward: 7\n");
    return RESULT;
}
