#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/2nd-Year/Basic-DSA/08_circular_linked_list.cpp"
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
    CircularList list;
    list.delete_first();                    // empty list
    CHECK(shown(list) == "List is empty\n");

    list.insert_end(5);                     // single element
    CHECK(shown(list) == "5 -> (back to 5)\n");
    list.delete_first();
    CHECK(shown(list) == "List is empty\n");

    list.insert_end(7);                     // duplicates
    list.insert_end(7);
    CHECK(shown(list) == "7 -> 7 -> (back to 7)\n");
    list.delete_first();
    CHECK(shown(list) == "7 -> (back to 7)\n");
    return RESULT;
}
