"""
Program : JSON and CSV files
Idea    : JSON is used by websites and apps, CSV is used by spreadsheets.
Time    : O(n)
"""

import csv
import json
import os

students = [
    {"name": "Amit", "marks": 78},
    {"name": "Priya", "marks": 91},
]

# JSON: Python data <-> text
text = json.dumps(students[0])              # dumps = to text
print("JSON text:", text)
print("Back to dict:", json.loads(text)["name"])    # loads = from text

with open("data.json", "w") as f:
    json.dump(students, f, indent=2)        # dump = to a file
with open("data.json") as f:
    print("From the JSON file:", len(json.load(f)), "students")

# CSV: rows and columns. newline="" avoids empty lines on Windows
with open("data.csv", "w", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=["name", "marks"])
    writer.writeheader()
    writer.writerows(students)

total = 0
with open("data.csv", newline="") as f:
    for row in csv.DictReader(f):
        print("From the CSV file:", row["name"], row["marks"])
        total += int(row["marks"])          # CSV values are always text
print("Average =", total / len(students))

os.remove("data.json")                      # delete the practice files
os.remove("data.csv")

"""
OUTPUT
------
JSON text: {"name": "Amit", "marks": 78}
Back to dict: Amit
From the JSON file: 2 students
From the CSV file: Amit 78
From the CSV file: Priya 91
Average = 84.5
"""
