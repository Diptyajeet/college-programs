/*
 * Program : Scope and static variables
 * Idea    : Local variables die when the function ends. static variables keep their value.
 * Time    : O(1)
 */

#include <stdio.h>

int total = 100;                    // global: every function can see it

void normal_counter()
{
    int count = 0;                  // made new on every call
    count++;
    printf("normal = %d, ", count);
}

void static_counter()
{
    static int count = 0;           // made once, keeps its value
    count++;
    printf("static = %d\n", count);
}

int main()
{
    for (int i = 0; i < 3; i++)
    {
        normal_counter();
        static_counter();
    }

    printf("Global total = %d\n", total);
    int total = 5;                  // hides the global one (avoid this!)
    printf("Local total = %d\n", total);
    {
        int total = 1;              // lives only inside these brackets
        printf("Block total = %d\n", total);
    }
    printf("After the block, total = %d\n", total);
    return 0;
}

/*
OUTPUT
------
normal = 1, static = 1
normal = 1, static = 2
normal = 1, static = 3
Global total = 100
Local total = 5
Block total = 1
After the block, total = 5
*/
