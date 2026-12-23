/*
 * Program : Subsets and permutations (recursion)
 * Idea    : Subsets: take or skip each item. Permutations: try every item in every place.
 * Time    : O(2^n) and O(n!)
 */

#include <stdio.h>
#include <string.h>

void subsets(const char *s, int i, char *chosen, int count)
{
    if (s[i] == '\0')
    {
        chosen[count] = '\0';
        printf(" {%s}", chosen);
        return;
    }
    chosen[count] = s[i];
    subsets(s, i + 1, chosen, count + 1);   // take it
    subsets(s, i + 1, chosen, count);       // skip it
}

void permutations(const char *s, int used[], char *word, int count)
{
    int n = strlen(s);
    if (count == n)
    {
        word[count] = '\0';
        printf(" %s", word);
        return;
    }
    for (int i = 0; i < n; i++)
        if (!used[i])
        {
            used[i] = 1;
            word[count] = s[i];
            permutations(s, used, word, count + 1);
            used[i] = 0;                    // undo (backtrack)
        }
}

int main()
{
    char work[10];
    int used[10] = {0};
    printf("Subsets of abc:");
    subsets("abc", 0, work, 0);
    printf("\nPermutations of abc:");
    permutations("abc", used, work, 0);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Subsets of abc: {abc} {ab} {ac} {a} {bc} {b} {c} {}
Permutations of abc: abc acb bac bca cab cba
*/
