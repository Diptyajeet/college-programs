/*
 * Program : Pass or fail, and grade
 * Idea    : Pass needs 33 in every subject AND an average of 40. Then an if-else ladder picks the grade.
 * Time    : O(1)
 */

#include <iostream>
using namespace std;

char find_grade(double average)
{
    if (average >= 90) return 'A';
    if (average >= 80) return 'B';  // we reach here only if average < 90
    if (average >= 70) return 'C';
    if (average >= 60) return 'D';
    return 'E';
}

int main()
{
    double m1, m2, m3;
    cout << "Enter marks of 3 subjects: ";
    cin >> m1 >> m2 >> m3;

    double average = (m1 + m2 + m3) / 3;
    cout << "Average = " << average << endl;

    // || means OR: one low mark is enough to fail
    if (m1 < 33 || m2 < 33 || m3 < 33 || average < 40)
        cout << "Result: Fail" << endl;
    else
        cout << "Result: Pass\nGrade: " << find_grade(average) << endl;
    return 0;
}

/*
OUTPUT
------
Enter marks of 3 subjects: 78 85 91
Average = 84.6667
Result: Pass
Grade: B
*/
