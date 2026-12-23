/*
 * Program : Student records
 * Idea    : Keep related data (roll, name, marks) together as one record.
 * Time    : O(n)
 */

#include <stdio.h>

// One Student = roll + name + marks kept together
struct Student
{
    int roll;
    char name[30];
    float marks;
};

int main()
{
    struct Student s[] = {
        {1, "Amit", 78.5},
        {2, "Priya", 91.0},
        {3, "Rahul", 66.0}
    };
    int n = 3, top = 0;

    printf("Roll  Name    Marks\n");
    for (int i = 0; i < n; i++)
    {
        printf("%-5d %-7s %.1f\n", s[i].roll, s[i].name, s[i].marks);
        if (s[i].marks > s[top].marks)
            top = i;                        // remember the best student
    }

    struct Student *p = &s[top];
    printf("Topper: %s\n", p->name);        // p->name is same as (*p).name
    return 0;
}

/*
OUTPUT
------
Roll  Name    Marks
1     Amit    78.5
2     Priya   91.0
3     Rahul   66.0
Topper: Priya
*/
