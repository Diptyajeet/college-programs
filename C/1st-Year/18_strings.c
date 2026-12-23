/*
 * Program : String length, reverse, palindrome and vowels
 * Idea    : A string is a list of characters, so we can visit it with a loop.
 * Time    : O(n)
 */

#include <stdio.h>
#include <string.h>

int main()
{
    char word[50], reversed[50];
    printf("Enter a word: ");
    scanf("%49s", word);            // no & needed: an array name is an address

    int length = strlen(word);
    int vowels = 0;

    for (int i = 0; i < length; i++)
    {
        reversed[i] = word[length - 1 - i];     // copy from the end
        if (strchr("aeiouAEIOU", word[i]))      // is it in the vowel list?
            vowels++;
    }
    reversed[length] = '\0';        // every C string must end with \0

    printf("Length = %d\n", length);
    printf("Reverse = %s\n", reversed);
    printf("Vowels = %d\n", vowels);

    // strcmp gives 0 when both strings are equal
    if (strcmp(word, reversed) == 0)
        printf("%s is a palindrome\n", word);
    else
        printf("%s is not a palindrome\n", word);
    return 0;
}

/*
OUTPUT
------
Enter a word: madam
Length = 5
Reverse = madam
Vowels = 2
madam is a palindrome
*/
