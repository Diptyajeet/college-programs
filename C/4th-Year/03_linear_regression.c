/*
 * Program : ML: linear regression
 * Idea    : Find the straight line y = mx + c with the smallest squared error.
 * Time    : O(n)
 */

#include <stdio.h>

int main()
{
    float hours[] = {1, 2, 3, 4, 5};
    float marks[] = {35, 45, 50, 62, 68};
    int n = 5;
    float sx = 0, sy = 0, sxy = 0, sxx = 0;

    for (int i = 0; i < n; i++)
    {
        sx += hours[i];
        sy += marks[i];
        sxy += hours[i] * marks[i];
        sxx += hours[i] * hours[i];
    }
    // Least squares formulas
    float m = (n * sxy - sx * sy) / (n * sxx - sx * sx);
    float c = (sy - m * sx) / n;

    printf("Line: marks = %.2f x hours + %.2f\n", m, c);
    printf("Prediction for 6 hours = %.2f\n", m * 6 + c);
    return 0;
}

/*
OUTPUT
------
Line: marks = 8.30 x hours + 27.10
Prediction for 6 hours = 76.90
*/
