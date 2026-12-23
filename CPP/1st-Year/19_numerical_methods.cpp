/*
 * Program : Root finding, differentiation and integration
 * Idea    : Bisection halves the interval, Newton follows the tangent, Trapezoidal and Simpson add small areas. f(x) = x^3 - x - 2
 * Time    : O(n)
 */

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

double f(double x)  { return x * x * x - x - 2; }
double df(double x) { return 3 * x * x - 1; }       // derivative of f

// The root is between a and b, because f(a) and f(b) have opposite signs
double bisection(double a, double b)
{
    while (b - a > 0.00001)
    {
        double mid = (a + b) / 2;
        if (f(a) * f(mid) <= 0)
            b = mid;                // root is in the left half
        else
            a = mid;                // root is in the right half
    }
    return (a + b) / 2;
}

double newton_raphson(double x)
{
    for (int i = 0; i < 20; i++)
    {
        double next = x - f(x) / df(x);
        if (fabs(next - x) < 0.00001)
            return next;
        x = next;
    }
    return x;
}

double trapezoidal(double a, double b, int n)
{
    double h = (b - a) / n, sum = f(a) + f(b);
    for (int i = 1; i < n; i++)
        sum += 2 * f(a + i * h);
    return sum * h / 2;
}

// n must be even
double simpson(double a, double b, int n)
{
    double h = (b - a) / n, sum = f(a) + f(b);
    for (int i = 1; i < n; i++)
        sum += (i % 2 == 0 ? 2 : 4) * f(a + i * h);
    return sum * h / 3;
}

int main()
{
    double h = 0.001;
    cout << fixed << setprecision(4);
    cout << "Root by Bisection      = " << bisection(1, 2) << endl;
    cout << "Root by Newton-Raphson = " << newton_raphson(1.5) << endl;
    cout << "Slope of f at x = 2    = " << (f(2 + h) - f(2 - h)) / (2 * h) << endl;
    cout << "Area 2 to 4 Trapezoidal = " << trapezoidal(2, 4, 100) << endl;
    cout << "Area 2 to 4 Simpson     = " << simpson(2, 4, 100) << endl;
    return 0;
}

/*
OUTPUT
------
Root by Bisection      = 1.5214
Root by Newton-Raphson = 1.5214
Slope of f at x = 2    = 11.0000
Area 2 to 4 Trapezoidal = 50.0012
Area 2 to 4 Simpson     = 50.0000
*/
