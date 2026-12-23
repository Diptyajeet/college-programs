"""
Program : DBMS: SQL with SQLite
Idea    : CREATE, INSERT, SELECT, WHERE, GROUP BY, HAVING, JOIN, subquery, VIEW and UPDATE.
"""

import sqlite3                          # comes with Python, no install needed

db = sqlite3.connect(":memory:")        # temporary database inside RAM


def run(title, sql):
    print(title)
    for row in db.execute(sql):
        print("  ", *row)


# CREATE tables. Constraints protect the data.
db.execute("CREATE TABLE dept (id INTEGER PRIMARY KEY, name TEXT NOT NULL)")
db.execute("""
    CREATE TABLE student (
        roll  INTEGER PRIMARY KEY,
        name  TEXT NOT NULL,
        marks INTEGER CHECK (marks BETWEEN 0 AND 100),
        dept  INTEGER REFERENCES dept(id)
    )
""")

# INSERT. The ? marks keep us safe from SQL injection.
db.executemany("INSERT INTO dept VALUES (?, ?)", [(1, "CSE"), (2, "ECE")])
db.executemany("INSERT INTO student VALUES (?, ?, ?, ?)", [
    (1, "Amit", 78, 1), (2, "Priya", 91, 1), (3, "Rahul", 66, 2), (4, "Sneha", 85, 2),
])

run("WHERE + ORDER BY:",
    "SELECT name, marks FROM student WHERE marks > 70 ORDER BY marks DESC")

run("LIKE (names starting with P):",
    "SELECT name FROM student WHERE name LIKE 'P%'")

run("JOIN (student with department):",
    "SELECT s.name, d.name FROM student s JOIN dept d ON s.dept = d.id ORDER BY s.roll")

run("GROUP BY + HAVING (average above 80):",
    """SELECT d.name, AVG(s.marks) FROM student s JOIN dept d ON s.dept = d.id
       GROUP BY d.name HAVING AVG(s.marks) > 80""")

run("Subquery (above the class average):",
    "SELECT name FROM student WHERE marks > (SELECT AVG(marks) FROM student)")

db.execute("CREATE VIEW topper AS SELECT name, MAX(marks) FROM student")
run("VIEW (topper):", "SELECT * FROM topper")

db.execute("UPDATE student SET marks = 70 WHERE name = 'Rahul'")
db.execute("DELETE FROM student WHERE name = 'Amit'")
run("After UPDATE and DELETE:", "SELECT name, marks FROM student")

db.close()

"""
OUTPUT
------
WHERE + ORDER BY:
   Priya 91
   Sneha 85
   Amit 78
LIKE (names starting with P):
   Priya
JOIN (student with department):
   Amit CSE
   Priya CSE
   Rahul ECE
   Sneha ECE
GROUP BY + HAVING (average above 80):
   CSE 84.5
Subquery (above the class average):
   Priya
   Sneha
VIEW (topper):
   Priya 91
After UPDATE and DELETE:
   Priya 91
   Rahul 70
   Sneha 85
"""
