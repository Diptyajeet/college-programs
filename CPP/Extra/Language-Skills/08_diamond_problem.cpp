/*
 * Program : Diamond problem and virtual inheritance
 * Idea    : Two parents share one grandparent. virtual makes sure there is only ONE copy of it.
 */

#include <iostream>
using namespace std;

/*        Device
          /    \
     Printer  Scanner
          \    /
        AllInOne          <- looks like a diamond */

class Device
{
public:
    int id = 0;
    Device() { cout << "Device created" << endl; }
    virtual ~Device() {}            // needed when we delete through a base pointer
};

// Without the word virtual, AllInOne would get TWO Device parts,
// and "machine.id" would give an error: which id?
class Printer : virtual public Device
{
public:
    void print() { cout << "Printing from device " << id << endl; }
};

class Scanner : virtual public Device
{
public:
    void scan() { cout << "Scanning from device " << id << endl; }
};

class AllInOne : public Printer, public Scanner
{
};

int main()
{
    AllInOne machine;               // "Device created" appears only once
    machine.id = 7;
    machine.print();
    machine.scan();                 // both see the same id
    return 0;
}

/*
OUTPUT
------
Device created
Printing from device 7
Scanning from device 7
*/
