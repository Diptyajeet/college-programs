/*
 * Program : Matrix addition, multiplication and transpose
 * Idea    : Multiply: row of A x column of B, then add the products.
 * Time    : multiply O(n^3)
 */

#include <stdio.h>
#define N 2

void print_matrix(const char *name, int m[N][N])
{
    printf("%s\n", name);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%4d", m[i][j]);
        printf("\n");
    }
}

int main()
{
    int a[N][N] = {{1, 2}, {3, 4}};
    int b[N][N] = {{5, 6}, {7, 8}};
    int sum[N][N], product[N][N], transpose[N][N];

    for (int i = 0; i < N; i++)             // i = row
        for (int j = 0; j < N; j++)         // j = column
        {
            sum[i][j] = a[i][j] + b[i][j];
            transpose[j][i] = a[i][j];      // row becomes column

            product[i][j] = 0;
            for (int k = 0; k < N; k++)
                product[i][j] += a[i][k] * b[k][j];
        }

    print_matrix("A + B", sum);
    print_matrix("A x B", product);
    print_matrix("Transpose of A", transpose);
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
