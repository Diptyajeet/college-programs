/*
 * Program : Student records
 * Idea    : Keep related data (roll, name, marks) together as one record.
 * Time    : O(n)
 */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// One Student = roll + name + marks kept together
struct Student
{
    int roll;
    string name;
    double marks;
};

int main()
{
    vector<Student> students = {
        {1, "Amit", 78.5},
        {2, "Priya", 91},
        {3, "Rahul", 66}
    };
    Student top = students[0];

    cout << "Roll\tName\tMarks" << endl;        // \t = tab space
    for (auto &s : students)
    {
        cout << s.roll << "\t" << s.name << "\t" << s.marks << endl;
        if (s.marks > top.marks)
            top = s;                            // remember the best student
    }
    cout << "Topper: " << top.name << endl;
    return 0;
}

/*
OUTPUT
------
Roll	Name	Marks
1	Amit	78.5
2	Priya	91
3	Rahul	66
Topper: Priya
*/
