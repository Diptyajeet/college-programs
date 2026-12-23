"""
Program : Dataclasses and type hints
Idea    : Python writes the constructor and the printing for us.
"""

from dataclasses import dataclass, field


@dataclass
class Student:
    name: str                       # type hint: name should be text
    marks: int = 0                  # default value
    subjects: list[str] = field(default_factory=list)   # a NEW list for each one

    def passed(self) -> bool:       # -> bool: this returns True or False
        return self.marks >= 40


a = Student("Amit", 78, ["DSA"])
b = Student("Rahul")
print(a)                            # nice printing without extra work
print(b)
print("Did Amit pass?", a.passed())
print("Same data is equal:", a == Student("Amit", 78, ["DSA"]))


@dataclass(frozen=True, order=True)     # cannot change, and can be sorted
class Version:
    major: int
    minor: int


print("Newest:", max(Version(1, 9), Version(2, 0), Version(1, 12)))
# Note: Python does not check type hints. Tools like mypy do.

"""
OUTPUT
------
Student(name='Amit', marks=78, subjects=['DSA'])
Student(name='Rahul', marks=0, subjects=[])
Did Amit pass? True
Same data is equal: True
Newest: Version(major=2, minor=0)
"""
