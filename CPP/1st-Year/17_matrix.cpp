/*
 * Program : Matrix addition, multiplication and transpose
 * Idea    : Multiply: row of A x column of B, then add the products.
 * Time    : multiply O(n^3)
 */

#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matrix;     // short name for a 2D vector

void print(string name, const Matrix &m)
{
    cout << name << endl;
    for (auto &row : m)
    {
        for (int x : row)
            cout << setw(4) << x;       // setw(4) = use 4 places
        cout << endl;
    }
}

int main()
{
    const int N = 2;
    Matrix a = {{1, 2}, {3, 4}}, b = {{5, 6}, {7, 8}};
    Matrix sum(N, vector<int>(N)), product = sum, transpose = sum;  // all zeros

    for (int i = 0; i < N; i++)             // i = row
        for (int j = 0; j < N; j++)         // j = column
        {
            sum[i][j] = a[i][j] + b[i][j];
            transpose[j][i] = a[i][j];      // row becomes column
            for (int k = 0; k < N; k++)
                product[i][j] += a[i][k] * b[k][j];
        }

    print("A + B", sum);
    print("A x B", product);
    print("Transpose of A", transpose);
    return 0;
}

/*
OUTPUT
------
A + B
   6   8
  10  12
A x B
  19  22
  43  50
Transpose of A
   1   3
   2   4
*/
