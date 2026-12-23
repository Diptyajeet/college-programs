/*
 * Program : Pointers and passing values to functions
 * Idea    : See what happens to the original variable when a function changes its copy, and when it changes the original.
 * Time    : O(1)
 */

#include <iostream>
using namespace std;

// Call by value: a and b are only COPIES
void swap_copy(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    cout << "Inside swap_copy: " << a << " " << b << endl;
}

// Using pointers: a and b hold ADDRESSES of the originals
void swap_pointer(int *a, int *b)
{
    int temp = *a;              // *a = value stored at address a
    *a = *b;
    *b = temp;
}

// Using references (only in C++): a and b are other NAMES of the originals
void swap_reference(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

int main()
{
    int i = 63;
    int *j = &i;                // pointer: stores the address of i
    int &r = i;                 // reference: another name for i
    cout << "i = " << i << ", *j = " << *j << ", r = " << r << endl;

    *j = 100;
    cout << "After *j = 100, i = " << i << endl;

    int x = 1, y = 6;
    swap_copy(x, y);
    cout << "After swap_copy:      " << x << " " << y << " (not changed)" << endl;
    swap_pointer(&x, &y);
    cout << "After swap_pointer:   " << x << " " << y << " (changed)" << endl;
    swap_reference(x, y);
    cout << "After swap_reference: " << x << " " << y << " (changed back)" << endl;
    return 0;
}

/*
OUTPUT
------
i = 63, *j = 63, r = 63
After *j = 100, i = 100
Inside swap_copy: 6 1
After swap_copy:      1 6 (not changed)
After swap_pointer:   6 1 (changed)
After swap_reference: 1 6 (changed back)
*/
