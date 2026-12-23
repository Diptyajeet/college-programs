/*
 * Program : Common mistakes in C
 * Idea    : Each part shows the wrong way in a comment and the correct way in code.
 */

#include <stdio.h>
#include <string.h>

int main()
{
    // 1) WRONG: float avg = 7 / 2;      gives 3, both are int
    float avg = 7 / 2.0;
    printf("1) 7 / 2.0 = %.1f\n", avg);

    // 2) WRONG: if (x = 5)              = stores, == compares
    int x = 3;
    printf("2) x == 5 is %s\n", x == 5 ? "true" : "false");

    // 3) WRONG: scanf("%d", x);         scanf needs the address
    int read_ok = sscanf("25", "%d", &x);   // sscanf reads from a text
    printf("3) Values read = %d, x = %d\n", read_ok, x);

    // 4) WRONG: if (a == b)             compares addresses, not text
    char a[] = "hello", b[] = "hello";
    printf("4) strcmp says %s\n", strcmp(a, b) == 0 ? "equal" : "different");

    // 5) WRONG: for (i = 0; i <= 3; i++) index 3 is outside the array
    int list[3] = {1, 2, 3}, sum = 0;
    for (int i = 0; i < 3; i++)
        sum += list[i];
    printf("5) Sum = %d\n", sum);

    // 6) WRONG: char word[5] = "hello"; no place for the hidden \0
    char word[6] = "hello";
    printf("6) %s needs %d places\n", word, (int)strlen(word) + 1);

    // 7) WRONG: if (0.1 + 0.2 == 0.3)      decimals are not exact
    double diff = (0.1 + 0.2) - 0.3;
    printf("7) Close enough? %s\n", diff < 1e-9 && diff > -1e-9 ? "Yes" : "No");

    // 8) WRONG: printf("%d %d", n, n++); the order is not fixed in C
    int n = 4;
    printf("8) n = %d, ", n);
    n++;
    printf("then n = %d\n", n);
    return 0;
}

/*
OUTPUT
------
1) 7 / 2.0 = 3.5
2) x == 5 is false
3) Values read = 1, x = 25
4) strcmp says equal
5) Sum = 6
6) hello needs 6 places
7) Close enough? Yes
8) n = 4, then n = 5
*/
