/*
 * Program : Area of rectangle and circle, volume of cylinder
 * Idea    : Rectangle = l x w, circle = pi x r x r, cylinder = circle area x height.
 * Time    : O(1)
 */

#include <stdio.h>
#define PI 3.14159

int main()
{
    int length, width;
    printf("Enter length and width of the rectangle: ");
    scanf("%d %d", &length, &width);
    printf("Area of rectangle = %d\n", length * width);

    float radius, height;
    printf("Enter radius and height of the cylinder: ");
    scanf("%f %f", &radius, &height);

    float area = PI * radius * radius;
    float volume = area * height;       // reuse the circle area
    printf("Area of circle = %.2f\n", area);
    printf("Volume of cylinder = %.2f\n", volume);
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
