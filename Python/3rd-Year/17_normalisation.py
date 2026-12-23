"""
Program : DBMS: Normalisation (1NF, 2NF, 3NF)
Idea    : Split a table step by step, so every fact is stored only once.
"""

def show(title, rows):
    print(title)
    for row in rows:
        print("  ", *row)


def unique(rows):
    """Removes repeated rows and keeps the order."""
    return list(dict.fromkeys(rows))


# Not normalised: the last column has many values in one cell
# (roll, name, dept, head of dept, "subject:marks, ...")
raw = [
    (1, "Amit", "CSE", "Dr.Sen", "DBMS:78, OS:66"),
    (2, "Priya", "CSE", "Dr.Sen", "DBMS:91, OS:85"),
    (3, "Rahul", "ECE", "Dr.Roy", "OS:70"),
]

# 1NF: one value in each cell. Key = (roll, subject)
first = []
for roll, name, dept, head, results in raw:
    for item in results.split(", "):
        subject, marks = item.split(":")
        first.append((roll, name, dept, head, subject, int(marks)))
show("1NF: roll, name, dept, head, subject, marks", first)

# 2NF: every column needs the WHOLE key.
# name, dept and head need only roll, so they move to their own table
student = unique([(r, n, d, h) for r, n, d, h, s, m in first])
result = [(r, s, m) for r, n, d, h, s, m in first]
show("\n2NF student: roll, name, dept, head", student)
show("2NF result: roll, subject, marks", result)

# 3NF: columns need ONLY the key, not another column.
# head depends on dept (roll -> dept -> head), so it moves out
department = unique([(d, h) for r, n, d, h in student])
student3 = [(r, n, d) for r, n, d, h in student]
show("\n3NF student: roll, name, dept", student3)
show("3NF department: dept, head", department)

# Why? If CSE gets a new head, count the rows we must change
print("\nRows to change for a new head of CSE:")
for form, rows in (("1NF", first), ("2NF", student), ("3NF", department)):
    print("  ", form, "=", sum("Dr.Sen" in row for row in rows))

# Nothing is lost: joining the tables gives the 1NF rows again
heads = dict(department)
info = {r: (n, d, heads[d]) for r, n, d in student3}
joined = [(r, *info[r], s, m) for r, s, m in result]
print("Join gives the same data:", joined == first)

"""
OUTPUT
------
1NF: roll, name, dept, head, subject, marks
   1 Amit CSE Dr.Sen DBMS 78
   1 Amit CSE Dr.Sen OS 66
   2 Priya CSE Dr.Sen DBMS 91
   2 Priya CSE Dr.Sen OS 85
   3 Rahul ECE Dr.Roy OS 70

2NF student: roll, name, dept, head
   1 Amit CSE Dr.Sen
   2 Priya CSE Dr.Sen
   3 Rahul ECE Dr.Roy
2NF result: roll, subject, marks
   1 DBMS 78
   1 OS 66
   2 DBMS 91
   2 OS 85
   3 OS 70

3NF student: roll, name, dept
   1 Amit CSE
   2 Priya CSE
   3 Rahul ECE
3NF department: dept, head
   CSE Dr.Sen
   ECE Dr.Roy

Rows to change for a new head of CSE:
   1NF = 4
   2NF = 2
   3NF = 1
Join gives the same data: True
"""
