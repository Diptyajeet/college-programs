/*
 * Program : Safe input and error checking
 * Idea    : Never trust input. Read a full line, then check that it really is a number.
 * Time    : O(n)
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

// Returns 1 and saves the number only if the text is a correct int
int to_int(const char *text, int *result)
{
    char *end;                              // where the reading stopped
    errno = 0;
    long value = strtol(text, &end, 10);    // 10 = decimal number

    if (end == text)
        return 0;                           // no digits at all
    if (*end != '\n' && *end != '\0')
        return 0;                           // extra text, like 12abc
    if (errno == ERANGE || value > INT_MAX || value < INT_MIN)
        return 0;                           // too big or too small
    *result = (int)value;
    return 1;
}

int main()
{
    char line[50];
    int number;

    while (1)
    {
        printf("Enter a whole number: ");
        // fgets never writes more than the array can hold
        if (fgets(line, sizeof(line), stdin) == NULL)
            return 1;                       // input ended
        if (to_int(line, &number))
            break;
        printf("That is not a correct number. Try again.\n");
    }
    printf("You entered %d\n", number);
    return 0;
}

/*
OUTPUT
------
Enter a whole number: 12abc
That is not a correct number. Try again.
Enter a whole number: 42
You entered 42
*/
