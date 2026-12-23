/*
 * Program : Macros and the preprocessor
 * Idea    : #define replaces text BEFORE compiling, so brackets are very important.
 */

#include <stdio.h>

#define SIZE 5                          // a constant
#define BAD_SQUARE(x)  x * x            // wrong: no brackets
#define SQUARE(x)      ((x) * (x))      // correct
#define MAX(a, b)      ((a) > (b) ? (a) : (b))
#define PRINT_INT(v)   printf(#v " = %d\n", v)     // #v turns the name into text

#define DEBUG 1                         // change to 0 to hide debug messages

int main()
{
    // 2 + 3 * 2 + 3 = 11, because macros only replace text
    printf("BAD_SQUARE(2 + 3) = %d\n", BAD_SQUARE(2 + 3));
    printf("SQUARE(2 + 3) = %d\n", SQUARE(2 + 3));
    printf("MAX(4, 9) = %d\n", MAX(4, 9));

    int marks = 85;
    PRINT_INT(marks);
    PRINT_INT(SIZE);

#if DEBUG                               // this part is compiled only if DEBUG is 1
    printf("Debug: line number %d\n", __LINE__);
#endif
    return 0;
}

/*
OUTPUT
------
BAD_SQUARE(2 + 3) = 11
SQUARE(2 + 3) = 25
MAX(4, 9) = 9
marks = 85
SIZE = 5
Debug: line number 23
*/
