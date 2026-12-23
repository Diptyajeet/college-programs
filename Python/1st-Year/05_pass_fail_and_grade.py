"""
Program : Pass or fail, and grade
Idea    : Pass needs 33 in every subject AND an average of 40. Then an if-else ladder picks the grade.
Time    : O(1)
"""

def find_grade(average):
    if average >= 90:
        return "A"
    elif average >= 80:             # we reach here only if average < 90
        return "B"
    elif average >= 70:
        return "C"
    elif average >= 60:
        return "D"
    else:
        return "E"


marks = list(map(float, input("Enter marks of 3 subjects: ").split()))
average = sum(marks) / len(marks)
print(f"Average = {average:.2f}")

# one low mark is enough to fail, so we check the smallest one
if min(marks) < 33 or average < 40:
    print("Result: Fail")
else:
    print("Result: Pass")
    print("Grade:", find_grade(average))

"""
OUTPUT
------
Enter marks of 3 subjects: 78 85 91
Average = 84.67
Result: Pass
Grade: B
"""
