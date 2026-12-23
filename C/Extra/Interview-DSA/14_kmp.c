/*
 * Program : KMP string matching
 * Idea    : When letters do not match, use what we already know about the pattern, and never go back in the text.
 * Time    : O(n + m)
 */

#include <stdio.h>
#include <string.h>
#define MAX 100

// lps[i] = length of the longest start of the pattern that is also
// the end of pattern[0..i]. Example: ABAB -> 0 0 1 2
void build_lps(const char *pattern, int lps[])
{
    int len = 0;
    lps[0] = 0;
    for (int i = 1; pattern[i] != '\0'; i++)
    {
        while (len > 0 && pattern[i] != pattern[len])
            len = lps[len - 1];     // try a shorter start
        if (pattern[i] == pattern[len])
            len++;
        lps[i] = len;
    }
}

// Saves all start positions in found[] and returns how many there are.
// The pattern can have up to MAX letters.
int kmp(const char *text, const char *pattern, int found[])
{
    int lps[MAX], m = strlen(pattern), matched = 0, count = 0;
    if (m == 0 || m > MAX)
        return 0;
    build_lps(pattern, lps);

    for (int i = 0; text[i] != '\0'; i++)       // i never goes back
    {
        while (matched > 0 && text[i] != pattern[matched])
            matched = lps[matched - 1];         // keep the part that still fits
        if (text[i] == pattern[matched])
            matched++;
        if (matched == m)
        {
            found[count++] = i - m + 1;
            matched = lps[matched - 1];         // look for the next one
        }
    }
    return count;
}

int main()
{
    const char *text = "ABABABCABAB", *pattern = "ABAB";
    int lps[MAX], found[MAX];

    printf("Text: %s, Pattern: %s\n", text, pattern);
    build_lps(pattern, lps);
    printf("LPS table:");
    for (int i = 0; i < (int)strlen(pattern); i++)
        printf(" %d", lps[i]);

    int count = kmp(text, pattern, found);
    printf("\nFound at index:");
    for (int i = 0; i < count; i++)
        printf(" %d", found[i]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Text: ABABABCABAB, Pattern: ABAB
LPS table: 0 0 1 2
Found at index: 0 2 7
*/
