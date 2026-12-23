"""
Program : OOP: class, constructor, inheritance, overriding
Idea    : A child class reuses its parent and changes only what is different.
Time    : O(1)
"""

from abc import ABC, abstractmethod


class Person(ABC):                      # ABC = abstract class, like an interface
    def __init__(self, name):           # constructor: runs at creation
        self.name = name

    @abstractmethod
    def show(self):                     # every child MUST write this
        pass


class Student(Person):                  # inheritance: Student is a Person
    def __init__(self, name, marks=0):  # default value instead of overloading
        super().__init__(name)          # call the parent constructor
        self.__marks = marks            # __ hides it from outside (encapsulation)

    def show(self):                     # overriding
        print(f"Student {self.name}, marks {self.__marks}")

    def __gt__(self, other):            # operator overloading for >
        return self.__marks > other.__marks


class Teacher(Person):
    def show(self):
        print("Teacher", self.name)


s1, s2, s3 = Student("Amit", 78), Student("Priya", 91), Student("Rahul")
people = [s1, s2, s3, Teacher("Dr. Sen")]

# Polymorphism: same call, different behaviour
for p in people:
    p.show()

print("Better marks:", end=" ")
(s1 if s1 > s2 else s2).show()          # uses our __gt__

"""
OUTPUT
------
Student Amit, marks 78
Student Priya, marks 91
Student Rahul, marks 0
Teacher Dr. Sen
Better marks: Student Priya, marks 91
"""
