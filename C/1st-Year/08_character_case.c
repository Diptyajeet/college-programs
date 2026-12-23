/*
 * Program : Uppercase, lowercase or neither
 * Idea    : Characters are stored as numbers (ASCII): A-Z is 65-90 and a-z is 97-122.
 * Time    : O(1)
 */

#include <stdio.h>

int main()
{
    char ch;
    printf("Enter a character: ");
    scanf("%c", &ch);

    printf("ASCII value = %d\n", ch);       // %d shows the number behind it

    if (ch >= 'a' && ch <= 'z')
        printf("%c is lowercase\n", ch);
    else if (ch >= 'A' && ch <= 'Z')
        printf("%c is uppercase\n", ch);
    else
        printf("%c is not an alphabet\n", ch);
    return 0;
}

/*
OUTPUT
------
Enter a character: g
ASCII value = 103
g is lowercase
*/
