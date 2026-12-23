/*
 * Program : enum, union and typedef
 * Idea    : enum names numbers, union shares one memory place, typedef gives a type a short name.
 * Time    : O(1)
 */

#include <stdio.h>

// enum: names for numbers. MON = 0, TUE = 1, WED = 2
enum Day { MON, TUE, WED };

// union: all members use the SAME memory, so only one is valid at a time
union Value
{
    int i;
    float f;
};

typedef enum { TYPE_INT, TYPE_FLOAT } Type;     // typedef: a short name

// Common use: remember which union member is valid now
typedef struct
{
    Type type;
    union Value value;
} Item;

void print(Item item)
{
    switch (item.type)
    {
    case TYPE_INT:
        printf("int: %d\n", item.value.i);
        break;                          // without break the next case also runs
    case TYPE_FLOAT:
        printf("float: %.2f\n", item.value.f);
        break;
    }
}

int main()
{
    enum Day today = WED;
    printf("WED is number %d\n", today);

    Item a = {TYPE_INT, {.i = 42}};
    Item b = {TYPE_FLOAT, {.f = 3.5f}};
    print(a);
    print(b);

    // int and float are 4 bytes each here, and the union is also 4, not 8
    printf("Size of union = %d bytes\n", (int)sizeof(union Value));
    return 0;
}

/*
OUTPUT
------
WED is number 2
int: 42
float: 3.50
Size of union = 4 bytes
*/
