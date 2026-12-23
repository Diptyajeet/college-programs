/*
 * Program : Valid brackets using a stack
 * Idea    : Push opening brackets. Each closing bracket must match the one on top.
 * Time    : O(n)
 */

#include <stdio.h>

int is_valid(const char *s)
{
    char stack[100];
    int top = -1;
    for (int i = 0; s[i] != '\0'; i++)
    {
        char ch = s[i];
        if (ch == '(' || ch == '[' || ch == '{')
        {
            if (top == 99)
                return 0;           // too long for this small stack
            stack[++top] = ch;
            continue;
        }
        if (top == -1)
            return 0;               // closing without opening
        char open = stack[top--];
        if ((ch == ')' && open != '(') || (ch == ']' && open != '[') ||
            (ch == '}' && open != '{'))
            return 0;               // wrong pair
    }
    return top == -1;               // nothing may be left open
}

int main()
{
    const char *tests[] = {"{[()]}", "([)]", "((", ")"};
    for (int i = 0; i < 4; i++)
        printf("%s is %s\n", tests[i], is_valid(tests[i]) ? "valid" : "not valid");
    return 0;
}

/*
OUTPUT
------
{[()]} is valid
([)] is not valid
(( is not valid
) is not valid
*/
