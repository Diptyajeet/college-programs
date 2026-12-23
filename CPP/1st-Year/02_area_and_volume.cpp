/*
 * Program : Area of rectangle and circle, volume of cylinder
 * Idea    : Rectangle = l x w, circle = pi x r x r, cylinder = circle area x height.
 * Time    : O(1)
 */

#include <iostream>
#include <iomanip>
using namespace std;

const double PI = 3.14159;          // const = cannot be changed

int main()
{
    int length, width;
    cout << "Enter length and width of the rectangle: ";
    cin >> length >> width;
    cout << "Area of rectangle = " << length * width << endl;

    double radius, height;
    cout << "Enter radius and height of the cylinder: ";
    cin >> radius >> height;

    double area = PI * radius * radius;
    cout << fixed << setprecision(2);       // show 2 digits after the point
    cout << "Area of circle = " << area << endl;
    cout << "Volume of cylinder = " << area * height << endl;
    return 0;
}

/*
OUTPUT
------
Enter length and width of the rectangle: 5 3
Area of rectangle = 15
Enter radius and height of the cylinder: 7 10
Area of circle = 153.94
Volume of cylinder = 1539.38
*/
