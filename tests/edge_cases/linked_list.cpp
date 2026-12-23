#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/2nd-Year/Basic-DSA/06_linked_list.cpp"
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
    LinkedList list;
    list.delete_value(5);                   // empty list
    list.reverse();
    CHECK(shown(list) == "NULL\n");

    list.insert_end(5);                     // single element
    list.reverse();
    CHECK(shown(list) == "5 -> NULL\n");
    list.delete_value(5);
    CHECK(shown(list) == "NULL\n");

    list.insert_start(7);                   // duplicates: only the first is deleted
    list.insert_end(7);
    list.insert_end(8);
    list.delete_value(7);
    CHECK(shown(list) == "7 -> 8 -> NULL\n");
    list.delete_value(100);                 // not in the list
    list.delete_value(8);
    CHECK(shown(list) == "7 -> NULL\n");
    return RESULT;
}
