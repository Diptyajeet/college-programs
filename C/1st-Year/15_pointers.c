/*
 * Program : Pointers and passing values to functions
 * Idea    : See what happens to the original variable when a function changes its copy, and when it changes the original.
 * Time    : O(1)
 */

#include <stdio.h>

// Call by value: a and b are only COPIES
void swap_copy(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    printf("Inside swap_copy: %d %d\n", a, b);
}

// Call by reference: a and b hold ADDRESSES of the originals
void swap_real(int *a, int *b)
{
    int temp = *a;              // *a = value stored at address a
    *a = *b;
    *b = temp;
}

int main()
{
    int i = 63;
    int *j = &i;                // j stores the address of i
    int **k = &j;               // k stores the address of j

    printf("i = %d, *j = %d, **k = %d\n", i, *j, **k);
    printf("Is j equal to the address of i? %s\n", j == &i ? "Yes" : "No");

    *j = 100;                   // change i through its pointer
    printf("After *j = 100, i = %d\n", i);
    // To see a real address: printf("%p", (void *)&i);  it changes every run

    int x = 1, y = 6;
    swap_copy(x, y);
    printf("After swap_copy:  x = %d, y = %d (not changed)\n", x, y);
    swap_real(&x, &y);
    printf("After swap_real:  x = %d, y = %d (changed)\n", x, y);
    return 0;
}

/*
OUTPUT
------
i = 63, *j = 63, **k = 63
Is j equal to the address of i? Yes
After *j = 100, i = 100
Inside swap_copy: 6 1
After swap_copy:  x = 1, y = 6 (not changed)
After swap_real:  x = 6, y = 1 (changed)
*/
