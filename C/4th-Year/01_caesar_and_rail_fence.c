/*
 * Program : Cryptography: substitution and transposition
 * Idea    : Caesar replaces each letter with one 3 places ahead. Rail fence only changes the order of letters.
 * Time    : O(n)
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

void caesar(const char *in, char *out, int key)
{
    int i;
    for (i = 0; in[i] != '\0'; i++)
    {
        if (isupper(in[i]))
            out[i] = (in[i] - 'A' + key + 26) % 26 + 'A';   // % 26: after Z comes A
        else
            out[i] = in[i];
    }
    out[i] = '\0';
}

// Rail fence with 2 rails: even positions first, then odd positions
void rail_fence(const char *in, char *out)
{
    int k = 0, n = strlen(in);
    for (int i = 0; i < n; i += 2) out[k++] = in[i];
    for (int i = 1; i < n; i += 2) out[k++] = in[i];
    out[k] = '\0';
}

void rail_fence_decrypt(const char *in, char *out)
{
    int k = 0, n = strlen(in);
    for (int i = 0; i < n; i += 2) out[i] = in[k++];
    for (int i = 1; i < n; i += 2) out[i] = in[k++];
    out[n] = '\0';
}

int main()
{
    const char *text = "HELLOWORLD";
    char secret[50], back[50];
    printf("Plain text:  %s\n", text);

    caesar(text, secret, 3);
    caesar(secret, back, -3);       // a negative key decrypts
    printf("Caesar:      %s -> %s\n", secret, back);

    rail_fence(text, secret);
    rail_fence_decrypt(secret, back);
    printf("Rail fence:  %s -> %s\n", secret, back);
    return 0;
}

/*
OUTPUT
------
Plain text:  HELLOWORLD
Caesar:      KHOORZRUOG -> HELLOWORLD
Rail fence:  HLOOLELWRD -> HELLOWORLD
*/
