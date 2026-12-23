/*
 * Program : Sliding window: longest substring without repeating letters
 * Idea    : Grow the window to the right. When a letter repeats, move the left side past its last place.
 * Time    : O(n)
 */

#include <stdio.h>

int main()
{
    const char *text = "abcabcbb";
    int last[256];                  // last index of every character
    int start = 0, best = 0, best_start = 0;

    for (int i = 0; i < 256; i++)
        last[i] = -1;               // not seen yet

    for (int i = 0; text[i] != '\0'; i++)
    {
        unsigned char ch = text[i];
        if (last[ch] >= start)
            start = last[ch] + 1;   // jump past the repeated letter
        last[ch] = i;

        if (i - start + 1 > best)
        {
            best = i - start + 1;
            best_start = start;
        }
    }
    printf("Text: %s\n", text);
    // %.*s prints only the given number of letters
    printf("Longest: %.*s, length = %d\n", best, text + best_start, best);
    return 0;
}

/*
OUTPUT
------
Text: abcabcbb
Longest: abc, length = 3
*/
