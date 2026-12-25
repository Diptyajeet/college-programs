/*
 * Program : Check if two words are anagrams
 * Idea    : Same letters, same count. Add 1 for the first word, take 1 away for the second. All must be 0.
 * Time    : O(n)
 */

#include <stdio.h>

int is_anagram(const char *s, const char *t)
{
    int count[256] = {0};
    for (int i = 0; s[i] != '\0'; i++)
        count[(unsigned char)s[i]]++;       // letters of s add 1
    for (int i = 0; t[i] != '\0'; i++)
        count[(unsigned char)t[i]]--;       // letters of t take 1 away

    for (int i = 0; i < 256; i++)
        if (count[i] != 0)                  // one word has more of this letter
            return 0;
    return 1;
}

int main()
{
    printf("listen, silent: %s\n", is_anagram("listen", "silent") ? "anagram" : "not anagram");
    printf("hello, world: %s\n", is_anagram("hello", "world") ? "anagram" : "not anagram");
    printf("aab, abb: %s\n", is_anagram("aab", "abb") ? "anagram" : "not anagram");
    return 0;
}

/*
OUTPUT
------
listen, silent: anagram
hello, world: not anagram
aab, abb: not anagram
*/
