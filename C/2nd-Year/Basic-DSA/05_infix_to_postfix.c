/*
 * Program : Infix to postfix, then evaluate
 * Idea    : Operators wait in a stack until a weaker operator or ) arrives. Example uses single digits.
 * Time    : O(n)
 */

#include <stdio.h>
#include <ctype.h>

int priority(char op)
{
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;                       // for '('
}

void to_postfix(const char infix[], char postfix[])
{
    char stack[50];
    int top = -1, k = 0;

    for (int i = 0; infix[i] != '\0'; i++)
    {
        char ch = infix[i];
        if (isdigit(ch))
            postfix[k++] = ch;                  // numbers go straight to output
        else if (ch == '(')
            stack[++top] = ch;
        else if (ch == ')')
        {
            while (stack[top] != '(')
                postfix[k++] = stack[top--];
            top--;                              // throw away '('
        }
        else
        {
            // stronger or equal operators must come out first
            while (top >= 0 && priority(stack[top]) >= priority(ch))
                postfix[k++] = stack[top--];
            stack[++top] = ch;
        }
    }
    while (top >= 0)
        postfix[k++] = stack[top--];
    postfix[k] = '\0';
}

int evaluate(const char postfix[])
{
    int stack[50], top = -1;
    for (int i = 0; postfix[i] != '\0'; i++)
    {
        char ch = postfix[i];
        if (isdigit(ch))
        {
            stack[++top] = ch - '0';            // '7' - '0' = 7
            continue;
        }
        int b = stack[top--];                   // second number comes out first
        int a = stack[top--];
        if (ch == '+') stack[++top] = a + b;
        if (ch == '-') stack[++top] = a - b;
        if (ch == '*') stack[++top] = a * b;
        if (ch == '/') stack[++top] = a / b;
    }
    return stack[top];
}

int main()
{
    char infix[] = "2+3*(7-4)/1", postfix[50];
    to_postfix(infix, postfix);
    printf("Infix:   %s\n", infix);
    printf("Postfix: %s\n", postfix);
    printf("Value:   %d\n", evaluate(postfix));
    return 0;
}

/*
OUTPUT
------
Infix:   2+3*(7-4)/1
Postfix: 2374-*1/+
Value:   11
*/
