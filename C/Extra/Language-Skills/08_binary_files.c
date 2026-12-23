/*
 * Program : Binary files: fwrite, fread, fseek
 * Idea    : Save whole records as they are in memory and jump directly to any record.
 * Time    : jump to a record O(1)
 */

#include <stdio.h>

struct Student
{
    int roll;
    char name[20];
    float marks;
};

int main()
{
    struct Student list[] = {{1, "Amit", 78.5}, {2, "Priya", 91}, {3, "Rahul", 66}};
    struct Student s;

    FILE *fp = fopen("data.bin", "wb+");        // b = binary, + = read and write
    if (fp == NULL)
    {
        printf("Could not open the file\n");
        return 1;
    }
    fwrite(list, sizeof(struct Student), 3, fp);    // write 3 records at once

    // Jump directly to record 2 (index 1) without reading record 1
    fseek(fp, 1 * sizeof(struct Student), SEEK_SET);
    if (fread(&s, sizeof(s), 1, fp) == 1)
        printf("Record 2: %d %s %.1f\n", s.roll, s.name, s.marks);

    // Change only that record. fread moved forward, so jump back first
    s.marks = 95;
    fseek(fp, 1 * sizeof(struct Student), SEEK_SET);
    fwrite(&s, sizeof(s), 1, fp);

    rewind(fp);                                 // go to the start
    printf("All records after the update:\n");
    while (fread(&s, sizeof(s), 1, fp) == 1)
        printf("%d %s %.1f\n", s.roll, s.name, s.marks);

    fclose(fp);
    remove("data.bin");                         // delete the practice file
    return 0;
}

/*
OUTPUT
------
Record 2: 2 Priya 91.0
All records after the update:
1 Amit 78.5
2 Priya 95.0
3 Rahul 66.0
*/
