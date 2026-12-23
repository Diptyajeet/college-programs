/*
 * Program : Pass or fail, and grade
 * Idea    : Pass needs 33 in every subject AND an average of 40. Then an if-else ladder picks the grade.
 * Time    : O(1)
 */

#include <stdio.h>

int main()
{
    float m1, m2, m3;
    printf("Enter marks of 3 subjects: ");
    scanf("%f %f %f", &m1, &m2, &m3);

    float average = (m1 + m2 + m3) / 3;
    printf("Average = %.2f\n", average);

    // || means OR: one low mark is enough to fail
    if (m1 < 33 || m2 < 33 || m3 < 33 || average < 40)
    {
        printf("Result: Fail\n");
        return 0;
    }
    printf("Result: Pass\n");

    char grade;
    if (average >= 90)
        grade = 'A';
    else if (average >= 80)     // we reach here only if average < 90
        grade = 'B';
    else if (average >= 70)
        grade = 'C';
    else if (average >= 60)
        grade = 'D';
    else
        grade = 'E';

    printf("Grade: %c\n", grade);
    return 0;
}

/*
OUTPUT
------
Enter marks of 3 subjects: 78 85 91
Average = 84.67
Result: Pass
Grade: B
*/
