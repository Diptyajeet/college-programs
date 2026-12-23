/*
 * Program : ML: linear regression
 * Idea    : Find the straight line y = mx + c with the smallest squared error.
 * Time    : O(n)
 */

#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

int main()
{
    vector<double> hours = {1, 2, 3, 4, 5};
    vector<double> marks = {35, 45, 50, 62, 68};
    int n = hours.size();
    double sx = 0, sy = 0, sxy = 0, sxx = 0;

    for (int i = 0; i < n; i++)
    {
        sx += hours[i];
        sy += marks[i];
        sxy += hours[i] * marks[i];
        sxx += hours[i] * hours[i];
    }
    // Least squares formulas
    double m = (n * sxy - sx * sy) / (n * sxx - sx * sx);
    double c = (sy - m * sx) / n;

    cout << fixed << setprecision(2);
    cout << "Line: marks = " << m << " x hours + " << c << endl;
    cout << "Prediction for 6 hours = " << m * 6 + c << endl;
    return 0;
}

/*
OUTPUT
------
Line: marks = 8.30 x hours + 27.10
Prediction for 6 hours = 76.90
*/
