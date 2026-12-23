/*
 * Program : OOP: class, constructor, inheritance, overriding
 * Idea    : A child class reuses its parent and changes only what is different.
 * Time    : O(1)
 */

#include <iostream>
#include <string>
using namespace std;

// Abstract class: works like an interface, it only says WHAT must exist
class Printable
{
public:
    virtual void print() const = 0;     // = 0 means the child must write it
    virtual ~Printable() {}
};

class Person
{
protected:                              // children can use it, outsiders cannot
    string name;

public:
    Person(string n) : name(n) {}       // constructor: runs at creation
};

// Multiple inheritance: Student is a Person AND is Printable
class Student : public Person, public Printable
{
    int marks;                          // private: hidden data (encapsulation)

public:
    Student(string n, int m) : Person(n), marks(m) {}
    Student(string n) : Person(n), marks(0) {}      // constructor overloading

    void print() const override
    {
        cout << "Student " << name << ", marks " << marks << endl;
    }

    // Operator overloading: compare two students with >
    bool operator>(const Student &other) const { return marks > other.marks; }
};

class Teacher : public Person, public Printable
{
public:
    Teacher(string n) : Person(n) {}
    void print() const override { cout << "Teacher " << name << endl; }
};

// Template: one function that works for many types
template <typename T>
T bigger(T a, T b)
{
    return a > b ? a : b;
}

int main()
{
    Student s1("Amit", 78), s2("Priya", 91), s3("Rahul");
    Teacher t("Dr. Sen");

    // Polymorphism: same call, different behaviour
    const Printable *people[] = {&s1, &s2, &s3, &t};
    for (const Printable *p : people)
        p->print();

    cout << "Better marks: ";
    bigger(s1, s2).print();             // uses our operator>
    cout << "bigger(3, 7) = " << bigger(3, 7) << endl;
    return 0;
}

/*
OUTPUT
------
Student Amit, marks 78
Student Priya, marks 91
Student Rahul, marks 0
Teacher Dr. Sen
Better marks: Student Priya, marks 91
bigger(3, 7) = 7
*/
