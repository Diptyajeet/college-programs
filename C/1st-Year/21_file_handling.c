/*
 * Program : Write to a file and read it back
 * Idea    : Open -> write -> close, then open -> read -> close.
 * Time    : O(n)
 */

#include <stdio.h>

int main()
{
    FILE *fp = fopen("notes.txt", "w");     // "w" = write (creates the file)
    if (fp == NULL)
    {
        printf("Could not open the file\n");
        return 1;
    }
    fprintf(fp, "Hello MAKAUT\n");
    fprintf(fp, "C file handling is easy\n");
    fclose(fp);                             // always close the file

    fp = fopen("notes.txt", "a");           // "a" = append (add at the end)
    fprintf(fp, "This line was added later\n");
    fclose(fp);

    char line[100];
    int count = 0;
    fp = fopen("notes.txt", "r");           // "r" = read
    while (fgets(line, sizeof(line), fp))   // stops at the end of the file
    {
        count++;
        printf("%d: %s", count, line);
    }
    fclose(fp);
    printf("Total lines = %d\n", count);

    remove("notes.txt");                    // delete the practice file
    return 0;
}

/*
OUTPUT
------
1: Hello MAKAUT
2: C file handling is easy
3: This line was added later
Total lines = 3
*/
