/*
 * Program : Compiler: simple lexical analyzer
 * Idea    : Read characters and group them into tokens: keyword, identifier, number, operator, symbol.
 * Time    : O(n)
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int is_keyword(const char *word)
{
    const char *keywords[] = {"int", "float", "if", "else", "while", "return"};
    for (int i = 0; i < 6; i++)
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    return 0;
}

int main()
{
    const char *code = "int total = a1 + 25;";
    int i = 0;
    printf("Code: %s\n", code);

    while (code[i] != '\0')
    {
        char word[30];
        int k = 0;

        if (isspace(code[i]))
            i++;                                    // ignore spaces
        else if (isalpha(code[i]) || code[i] == '_')
        {
            while (isalnum(code[i]) || code[i] == '_')  // read the full word
                word[k++] = code[i++];
            word[k] = '\0';
            printf("%-10s %s\n", is_keyword(word) ? "Keyword" : "Identifier", word);
        }
        else if (isdigit(code[i]))
        {
            while (isdigit(code[i]))
                word[k++] = code[i++];
            word[k] = '\0';
            printf("%-10s %s\n", "Number", word);
        }
        else
        {
            int is_operator = strchr("+-*/=<>", code[i]) != NULL;
            printf("%-10s %c\n", is_operator ? "Operator" : "Symbol", code[i]);
            i++;
        }
    }
    return 0;
}

/*
OUTPUT
------
Code: int total = a1 + 25;
Keyword    int
Identifier total
Operator   =
Identifier a1
Operator   +
Number     25
Symbol     ;
*/
